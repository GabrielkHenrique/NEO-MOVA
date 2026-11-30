/*
 * Regras do NEO MOVA, sem desenho e sem acesso à página.
 * Hoje este objeto simula o ESP32. Na próxima fase, estas regras passam para C++.
 * Nunca chamamos estes registros de telemetria real: tudo tem origem SIMULADOR.
 */
(function (raiz) {
  'use strict';
  function criarSimulador() {
    const META = 1100;
    const CASAS = [180, 380, 580, 780, 980];
    const estado = {
      fase: 'pronto', distancia: 85, valido: true, presente: false,
      posicao: 0, entregas: 0, tempo: 0, led: false, modoLed: 'automatico',
      ultimaEntrega: -1, sequencia: 0, eventos: [], origem: 'SIMULADOR'
    };
    let relogio = 0;
    let ultimaPresenca = false;

    function registrar(tipo, mensagem) {
      estado.sequencia++;
      estado.eventos.push({ seq: estado.sequencia, tempo: relogio,
        origem: 'SIMULADOR', tipo, mensagem });
      // O buffer tem tamanho fixo: não cresce para sempre durante a apresentação.
      if (estado.eventos.length > 100) estado.eventos.shift();
    }
    function atualizarLed() {
      const anterior = estado.led;
      if (estado.modoLed === 'automatico') {
        estado.led = estado.fase === 'jogando' && estado.presente;
      }
      if (anterior !== estado.led) registrar('LED', estado.led ? 'Saída simulada ligada' : 'Saída simulada desligada');
    }
    function sensor(distancia, valido = true) {
      const eraValido = estado.valido;
      estado.valido = Boolean(valido) && Number.isFinite(distancia) && distancia >= 2 && distancia <= 400;
      estado.distancia = estado.valido ? distancia : null;
      // Faixa simples e explícita nesta prévia. A filtragem física virá na bancada.
      estado.presente = estado.valido && distancia >= 10 && distancia <= 60;
      if (eraValido !== estado.valido) registrar('SENSOR', estado.valido ? 'Leitura simulada recuperada' : 'Sem eco simulado; avanço bloqueado');
      if (ultimaPresenca !== estado.presente) {
        registrar('SENSOR', estado.presente ? `Alvo na faixa (${distancia.toFixed(1)} cm simulados)` : 'Alvo ausente ou leitura inválida');
        ultimaPresenca = estado.presente;
      }
      atualizarLed();
    }
    function sessao(acao) {
      registrar('COMANDO', `Sessão: ${acao} (chamada local, sem HTTP)`);
      if (acao === 'iniciar' && ['pronto', 'concluido'].includes(estado.fase)) {
        estado.posicao = 0; estado.entregas = 0; estado.tempo = 0;
        estado.ultimaEntrega = -1; estado.fase = 'jogando'; estado.modoLed = 'automatico';
      } else if (acao === 'pausar' && estado.fase === 'jogando') estado.fase = 'pausado';
      else if (acao === 'retomar' && estado.fase === 'pausado') {
        estado.fase = 'jogando'; estado.modoLed = 'automatico';
      } else {
        registrar('REJEITADO', 'Comando incompatível com o estado atual');
        return false;
      }
      registrar('SESSAO', `Estado: ${estado.fase}`);
      atualizarLed();
      return true;
    }
    function led(modo) {
      if (!['ligar', 'desligar', 'automatico'].includes(modo)) return false;
      registrar('COMANDO', `LED: ${modo} (simulado; nenhum GPIO acessado)`);
      estado.modoLed = modo;
      if (modo !== 'automatico') {
        // O teste manual pausa o jogo para evitar regras concorrentes no atuador.
        if (estado.fase === 'jogando') {
          estado.fase = 'pausado'; registrar('SESSAO', 'Pausada para teste manual do LED');
        }
        estado.led = modo === 'ligar';
        registrar('LED', estado.led ? 'Saída simulada ligada' : 'Saída simulada desligada');
      } else atualizarLed();
      return true;
    }
    function avancar(segundos) {
      // Passos curtos evitam saltar casas após uma aba ficar suspensa.
      if (!Number.isFinite(segundos) || segundos <= 0) return;
      const dt = Math.min(segundos, 0.25);
      relogio += dt;
      if (estado.fase !== 'jogando') return;
      estado.tempo += dt;
      if (!estado.presente) return;
      estado.posicao = Math.min(META, estado.posicao + 26 * dt);
      // As entregas são decididas aqui. O desenho nunca concede pontos.
      if (estado.entregas < CASAS.length && estado.posicao >= CASAS[estado.entregas]) {
        estado.ultimaEntrega = estado.entregas;
        estado.entregas++;
        registrar('ENTREGA', `Carta ${estado.entregas}/5 entregue na vila (simulação)`);
      }
      if (estado.posicao >= META) {
        estado.fase = 'concluido';
        registrar('SESSAO', 'Viagem concluída: 5 cartas entregues');
        atualizarLed();
      }
    }
    registrar('BOOT', 'NEO MOVA iniciado no computador. Hardware NÃO conectado.');
    return { estado, sensor, sessao, led, avancar, META, CASAS };
  }
  raiz.NeoMova = { criarSimulador };
  // O mesmo arquivo pode ser testado pelo Node, sem navegador e sem bibliotecas.
  if (typeof module !== 'undefined') module.exports = { criarSimulador };
})(globalThis);
