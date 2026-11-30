#include <Arduino.h>
#include <WiFi.h>
#include <SPIFFS.h>
#include <esp_http_server.h>
#include <esp_system.h>
#include <cJSON.h>
#include "config.h"
#include "jogo.h"
#include "video.h"
#include "protocolo.h"
#include "pagina.h"

// HTTP executa na tarefa do ESP-IDF; loop adquire sensor e avança o jogo.
// O mutex protege estado e snapshot, nunca permanece preso durante envio.
neo::Jogo jogo;
neo::Video video;
SemaphoreHandle_t mutexEstado;
portMUX_TYPE mutexEco=portMUX_INITIALIZER_UNLOCKED;
volatile uint32_t ecoInicio=0,ecoDuracao=0;
volatile bool ecoPronto=false,ecoArmado=false,ecoSubiu=false;
bool esperandoEco=false,temAmostra=false;
uint32_t disparoUs=0,ultimoDisparo=0,ultimaAmostra=0,ultimoLoop=0;
char bootId[24];
uint32_t sequenciaQuadro=0,entregues=0,falhasEnvio=0;
struct Medida {uint32_t n=0,maximo=0;uint64_t soma=0;void adicionar(uint32_t us){n++;soma+=us;maximo=std::max(maximo,us);}};
Medida fisica,sensorTempo,desenho,httpTempo;

void IRAM_ATTR bordaEco(){
 portENTER_CRITICAL_ISR(&mutexEco);
 if(ecoArmado){
  uint32_t t=micros();
  if(digitalRead(PIN_ECHO)){ecoInicio=t;ecoSubiu=true;}
  else if(ecoSubiu){ecoDuracao=t-ecoInicio;ecoPronto=true;ecoArmado=false;}
 }
 portEXIT_CRITICAL_ISR(&mutexEco);
}
void aplicarLed(){digitalWrite(PIN_LED,(jogo.led==LED_ATIVO_ALTO)?HIGH:LOW);}
void adquirirSensor(uint32_t agora){
 uint32_t duracao=0;bool pronto;
 portENTER_CRITICAL(&mutexEco);pronto=ecoPronto;
 if(pronto){duracao=ecoDuracao;ecoPronto=false;}
 portEXIT_CRITICAL(&mutexEco);
 if(esperandoEco&&(pronto||uint32_t(micros()-disparoUs)>=ECHO_TIMEOUT_US)){
  portENTER_CRITICAL(&mutexEco);ecoArmado=false;portEXIT_CRITICAL(&mutexEco);
  esperandoEco=false;temAmostra=true;ultimaAmostra=agora;
  jogo.sensor(duracao*.0343f/2,pronto&&duracao<=ECHO_TIMEOUT_US);
 }
 if(temAmostra&&uint32_t(agora-ultimaAmostra)>SENSOR_VALIDADE_MS)jogo.sensor(0,false);
 if(!esperandoEco&&uint32_t(agora-ultimoDisparo)>=SENSOR_PERIODO_MS){
  ultimoDisparo=agora;
  portENTER_CRITICAL(&mutexEco);ecoPronto=false;ecoSubiu=false;ecoArmado=true;portEXIT_CRITICAL(&mutexEco);
  digitalWrite(PIN_TRIG,HIGH);delayMicroseconds(10);digitalWrite(PIN_TRIG,LOW);
  disparoUs=micros();esperandoEco=true;
 }
}
void numero(cJSON* o,const char* k,double v){cJSON_AddNumberToObject(o,k,v);}
void texto(cJSON* o,const char* k,const char* v){cJSON_AddStringToObject(o,k,v);}
void medida(cJSON* o,const char* k,const Medida& m){auto* v=cJSON_AddObjectToObject(o,k);numero(v,"amostras",m.n);numero(v,"media_us",m.n?double(m.soma)/m.n:0);numero(v,"max_us",m.maximo);}
cJSON* statusJson(){
 auto* r=cJSON_CreateObject();texto(r,"versao","neo-mova-1");texto(r,"origem","ESP32");texto(r,"boot_id",bootId);numero(r,"uptime_ms",millis());
 auto* s=cJSON_AddObjectToObject(r,"sensor");cJSON_AddBoolToObject(s,"valido",jogo.valido);
 if(jogo.valido)numero(s,"distancia_cm",jogo.distancia);else cJSON_AddNullToObject(s,"distancia_cm");
 if(temAmostra)numero(s,"idade_ms",uint32_t(millis()-ultimaAmostra));else cJSON_AddNullToObject(s,"idade_ms");
 auto* j=cJSON_AddObjectToObject(r,"jogo");texto(j,"fase",neo::nome(jogo.fase));numero(j,"pontos",jogo.pontos);numero(j,"vidas",jogo.vidas);numero(j,"combo",jogo.combo);
 auto* l=cJSON_AddObjectToObject(r,"led");texto(l,"modo",neo::nome(jogo.modo));cJSON_AddBoolToObject(l,"ligado",jogo.led);
 auto* v=cJSON_AddObjectToObject(r,"video");numero(v,"sequencia",sequenciaQuadro);texto(v,"formato",neo::FORMATO);
 auto* m=cJSON_AddObjectToObject(r,"metricas");numero(m,"heap_livre",ESP.getFreeHeap());numero(m,"heap_minimo",ESP.getMinFreeHeap());numero(m,"passos",jogo.passos);numero(m,"passos_descartados",jogo.atrasados);numero(m,"quadros_gerados",sequenciaQuadro);numero(m,"quadros_entregues",entregues);numero(m,"falhas_envio",falhasEnvio);medida(m,"fisica",fisica);medida(m,"sensor",sensorTempo);medida(m,"desenho",desenho);medida(m,"http",httpTempo);
 return r;
}
esp_err_t enviarJson(httpd_req_t* req,cJSON* obj){
 char* txt=cJSON_PrintUnformatted(obj);cJSON_Delete(obj);
 if(!txt)return httpd_resp_send_err(req,HTTPD_500_INTERNAL_SERVER_ERROR,"Memoria insuficiente");
 httpd_resp_set_type(req,"application/json; charset=utf-8");auto e=httpd_resp_send(req,txt,HTTPD_RESP_USE_STRLEN);cJSON_free(txt);return e;
}
esp_err_t enviarAudio(httpd_req_t* req){
 File arquivo=SPIFFS.open("/audio.ogg","r");
 if(!arquivo)return httpd_resp_send_err(req,HTTPD_404_NOT_FOUND,"Audio nao instalado");
 httpd_resp_set_type(req,"audio/ogg");httpd_resp_set_hdr(req,"Cache-Control","public, max-age=86400");
 uint8_t bloco[2048];esp_err_t resultado=ESP_OK;
 while(arquivo.available()){
  size_t n=arquivo.read(bloco,sizeof bloco);if(!n)break;
  resultado=httpd_resp_send_chunk(req,(const char*)bloco,n);if(resultado!=ESP_OK)break;
 }
 arquivo.close();if(resultado==ESP_OK)resultado=httpd_resp_send_chunk(req,nullptr,0);return resultado;
}
esp_err_t erro(httpd_req_t* req,const char* status,const char* msg){
 xSemaphoreTake(mutexEstado,portMAX_DELAY);jogo.agora=millis();jogo.registrar("REJEITADO",msg);xSemaphoreGive(mutexEstado);
 httpd_resp_set_status(req,status);auto* r=cJSON_CreateObject();texto(r,"erro",msg);return enviarJson(req,r);
}
esp_err_t atender(httpd_req_t* req){
 httpd_resp_set_hdr(req,"Cache-Control","no-store");
 const char* rota=req->uri;
 if(!strcmp(rota,"/audio.ogg")&&req->method==HTTP_GET)return enviarAudio(req);
 bool comando=!strcmp(rota,"/api/led")||!strcmp(rota,"/api/sessao");
 bool consulta=!strcmp(rota,"/")||!strcmp(rota,"/api/status")||!strcmp(rota,"/api/sensor")||!strcmp(rota,"/api/quadro")||!strcmp(rota,"/api/logs");
 if(!comando&&!consulta)return erro(req,"404 Not Found","Rota inexistente");
 if((comando&&req->method!=HTTP_POST)||(consulta&&req->method!=HTTP_GET)){
  httpd_resp_set_hdr(req,"Allow",comando?"POST":"GET");return erro(req,"405 Method Not Allowed","Metodo incorreto");
 }
 if(!strcmp(rota,"/")){httpd_resp_set_type(req,"text/html; charset=utf-8");return httpd_resp_send(req,PAGINA,sizeof(PAGINA)-1);}
 if(comando){
  // Limite aplicado antes de alocar ou receber corpo. Fechar ao rejeitar corpo não lido.
  if(req->content_len>128){httpd_resp_set_hdr(req,"Connection","close");erro(req,"413 Payload Too Large","Limite: 128 bytes");return ESP_FAIL;}
  char tipo[64]{};httpd_req_get_hdr_value_str(req,"Content-Type",tipo,sizeof tipo);
  char* fim=strchr(tipo,';');if(fim)*fim=0;
  if(strcasecmp(tipo,"application/json")){httpd_resp_set_hdr(req,"Connection","close");erro(req,"415 Unsupported Media Type","Use application/json");return ESP_FAIL;}
  char corpo[129]{};size_t recebidos=0;uint32_t inicioRecepcao=millis();
  while(recebidos<req->content_len){if(uint32_t(millis()-inicioRecepcao)>1500)return ESP_FAIL;int n=httpd_req_recv(req,corpo+recebidos,req->content_len-recebidos);if(n<=0)return ESP_FAIL;recebidos+=n;}
  if(uint32_t(millis()-inicioRecepcao)>1500)return ESP_FAIL;
  const char* chave=!strcmp(rota,"/api/led")?"modo":"acao";
  char valor[16]{};
  if(!neo::lerComando(corpo,recebidos,chave,valor))return erro(req,"400 Bad Request","JSON ou comando invalido");
  xSemaphoreTake(mutexEstado,portMAX_DELAY);jogo.agora=millis();
  bool ok=!strcmp(chave,"modo")?jogo.comandarLed(valor):jogo.sessao(valor);aplicarLed();
  cJSON* resposta=ok?statusJson():nullptr;xSemaphoreGive(mutexEstado);
  if(!ok)return erro(req,"409 Conflict","Transicao impossivel");
  return enviarJson(req,resposta);
 }
 if(!strcmp(rota,"/api/status")){
  xSemaphoreTake(mutexEstado,portMAX_DELAY);auto* r=statusJson();xSemaphoreGive(mutexEstado);return enviarJson(req,r);
 }
 if(!strcmp(rota,"/api/sensor")){
  xSemaphoreTake(mutexEstado,portMAX_DELAY);auto* r=cJSON_CreateObject();
  cJSON_AddBoolToObject(r,"valido",jogo.valido);
  if(jogo.valido)numero(r,"distancia_cm",jogo.distancia);else cJSON_AddNullToObject(r,"distancia_cm");
  if(temAmostra)numero(r,"idade_ms",uint32_t(millis()-ultimaAmostra));else cJSON_AddNullToObject(r,"idade_ms");
  xSemaphoreGive(mutexEstado);return enviarJson(req,r);
 }
 if(!strcmp(rota,"/api/quadro")){
  // Um único framebuffer, privado à tarefa HTTP. Loop nunca o modifica.
  uint32_t inicio=micros();xSemaphoreTake(mutexEstado,portMAX_DELAY);video.gerar(jogo);sequenciaQuadro++;desenho.adicionar(micros()-inicio);xSemaphoreGive(mutexEstado);
  char seq[16];snprintf(seq,sizeof seq,"%lu",(unsigned long)sequenciaQuadro);
  httpd_resp_set_type(req,"application/octet-stream");httpd_resp_set_hdr(req,"X-Quadro-Sequencia",seq);httpd_resp_set_hdr(req,"X-Quadro-Formato",neo::FORMATO);httpd_resp_set_hdr(req,"X-Boot-Id",bootId);
  auto e=httpd_resp_send(req,(const char*)video.quadro,sizeof video.quadro);
  xSemaphoreTake(mutexEstado,portMAX_DELAY);if(e==ESP_OK)entregues++;else falhasEnvio++;xSemaphoreGive(mutexEstado);return e;
 }
 auto* r=cJSON_CreateObject();texto(r,"boot_id",bootId);texto(r,"origem","ESP32");auto* lista=cJSON_AddArrayToObject(r,"eventos");
 xSemaphoreTake(mutexEstado,portMAX_DELAY);
 numero(r,"sequencia_inicial",jogo.totalEventos?jogo.eventos[jogo.inicioEventos].seq:0);numero(r,"sequencia_final",jogo.seq);numero(r,"descartados",jogo.descartados);
 for(unsigned i=0;i<jogo.totalEventos;i++){
  auto& ev=jogo.eventos[(jogo.inicioEventos+i)%100];auto* e=cJSON_CreateObject();numero(e,"seq",ev.seq);numero(e,"uptime_ms",ev.uptime);texto(e,"origem","ESP32");texto(e,"tipo",ev.tipo);texto(e,"mensagem",ev.mensagem);cJSON_AddItemToArray(lista,e);
 }
 xSemaphoreGive(mutexEstado);return enviarJson(req,r);
}
esp_err_t tratar(httpd_req_t* req){uint32_t t=micros();auto e=atender(req);xSemaphoreTake(mutexEstado,portMAX_DELAY);httpTempo.adicionar(micros()-t);xSemaphoreGive(mutexEstado);return e;}
void setup(){
 Serial.begin(115200);pinMode(PIN_TRIG,OUTPUT);digitalWrite(PIN_TRIG,LOW);pinMode(PIN_ECHO,INPUT);pinMode(PIN_LED,OUTPUT);aplicarLed();
 mutexEstado=xSemaphoreCreateMutex();if(!mutexEstado){Serial.println("Falha mutex");while(true)delay(1000);}
 snprintf(bootId,sizeof bootId,"%08lx%08lx",(unsigned long)esp_random(),(unsigned long)esp_random());
 jogo.registrar("BOOT","NEO MOVA; origem ESP32; logs volateis");
 attachInterrupt(digitalPinToInterrupt(PIN_ECHO),bordaEco,CHANGE);
 if(!SPIFFS.begin(false))Serial.println("Audio SPIFFS indisponivel; jogo funciona sem musica");
 WiFi.mode(WIFI_AP);
 if(!WiFi.softAP(AP_NOME,AP_SENHA)){Serial.println("Falha SoftAP");return;}
 Serial.printf("NEO MOVA boot=%s chip=%s rev=%d\n",bootId,ESP.getChipModel(),ESP.getChipRevision());
 Serial.printf("AP=%s HTTP=http://%s/\n",AP_NOME,WiFi.softAPIP().toString().c_str());
 httpd_config_t cfg=HTTPD_DEFAULT_CONFIG();cfg.uri_match_fn=httpd_uri_match_wildcard;cfg.stack_size=8192;cfg.max_open_sockets=4;cfg.lru_purge_enable=true;cfg.recv_wait_timeout=1;cfg.send_wait_timeout=1;
 httpd_handle_t servidor=nullptr;
 if(httpd_start(&servidor,&cfg)!=ESP_OK){Serial.println("Falha HTTP");return;}
 httpd_uri_t uri={};uri.uri="/*";uri.method=static_cast<httpd_method_t>(HTTP_ANY);uri.handler=tratar;
 if(httpd_register_uri_handler(servidor,&uri)!=ESP_OK)Serial.println("Falha rotas HTTP");
 ultimoLoop=millis();
}
void loop(){
 uint32_t agora=millis(),delta=agora-ultimoLoop;ultimoLoop=agora;
 xSemaphoreTake(mutexEstado,portMAX_DELAY);jogo.agora=agora;
 bool validoAntes=jogo.valido;
 uint32_t t=micros();adquirirSensor(agora);sensorTempo.adicionar(micros()-t);
 if(validoAntes!=jogo.valido){delta=0;jogo.acumulado=0;} // Sem recuperar tempo de falha.
 t=micros();jogo.avancar(delta);fisica.adicionar(micros()-t);aplicarLed();xSemaphoreGive(mutexEstado);
 delay(1); // Cede ao RTOS; não representa a frequência física.
}
