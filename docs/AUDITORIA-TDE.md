# Auditoria dos requisitos do TDE — 19/11/2026

Base: [regulamento oficial do TDE](TDE01-regulamento-tde.pdf), especialmente §§2.2, 4.1–4.5, 6.2 e Etapa 3. Requisito-chave: o ESP32 deve ser servidor ativo; o cliente pode ser Web, Mobile ou Terminal. A regra não exige o motor do jogo no ESP32. Matriz revisada para o Pipo Web original e [evidências desta refação](evidencias/2026-11-19-tde-web/MANIFESTO.md).

## Requisitos técnicos obrigatórios

| Regulamento | Estado atual | Evidência / o que falta |
|---|---|---|
| **4.1 — ESP32 com Wi-Fi** | **Atendido, com ressalva de documentação** | ESP32-D0WD-V3 identificado e firmware gravado. AP e HTTP reais responderam. Falta foto/modelo comercial legível da placa e registrar a montagem/FQBN efetivos; o build usa perfil genérico. |
| **4.2 — pelo menos um sensor físico** | **Validado fisicamente pela equipe; evidência digital a anexar** | A equipe informa que os sensores foram testados e funcionam. A última consulta automatizada foi feita sem alvo diante do HC-SR04 e retornou `valido:false`, `distancia_cm:null`; registrar uma leitura válida com alvo no campo de visão para fechar a evidência. |
| **4.2 — pelo menos um atuador físico** | **Parcial; comando comprovado, montagem não** | POST `/api/led` com `ligar`, `desligar` e `automatico` foi aceito pelo ESP32 e retornou os estados. Confirmar que o LED está montado no GPIO configurado e registrar mudança visual. |
| **4.3 — ESP32 como servidor ativo** | **Atendido no teste de rede** | A placa serve a página Pipo em `http://192.168.4.1/`, inicia o AP e responde a HTTP. O motor do Pipo é cliente navegador; o servidor permanece ativo no ESP32. |
| **4.4 — pelo menos um protocolo aceito** | **Atendido** | HTTP na porta 80, com rotas GET que responderam pela rede real. O regulamento não exige implementar HTTP, TCP e UDP juntos. |
| **4.5.1 — consultar leitura atualizada pela rede** | **Rota atendida; demonstração com alvo a registrar** | GET `/api/sensor` responde pela placa. A captura mais recente sem alvo retornou distância nula, enquanto a equipe informa validação física do sensor. Para a apresentação, colocar alvo/perna no campo de visão e registrar várias leituras válidas/variáveis. |
| **4.5.2 — enviar comando de rede ao atuador** | **Implementado e exercitado por HTTP** | O painel visível envia ligar/desligar/automático e mostra a resposta real da placa. Estado retornado representa GPIO comandado; validar LED físico na montagem. |
| **4.5.3 — mostrar conexão, sensor e atuador** | **Interface web atendida; físico parcial** | Página Pipo mostra painel de cliente/servidor, validade do sensor, modo/saída do LED e resposta HTTP. Repetir leitura com alvo e confirmar visualmente LED montado. |
| **3.3 — contexto prático justificável** | **Parcial / aprovação a confirmar** | Há uma experiência Pipo controlada por movimento, mas os documentos variam entre quebra-blocos e jogo Pipo. O tema aprovado e a justificativa prática final não foram localizados; confirmar se a mudança foi aprovada pelo professor. Evitar alegação de benefício clínico sem validação. |
| **3.4 — funcionamento físico real** | **Parcial; equipe relata sensores validados** | A equipe confirma validação física dos sensores; a consulta automatizada recente estava sem alvo. Falta anexar evidência de bancada com leitura válida e confirmar visualmente o LED. A captura do jogo local é ilustrativa e não substitui o vídeo físico. |

## Etapas, repositório e entrega

| Item do regulamento | Estado atual | Próxima evidência necessária |
|---|---|---|
| **Etapa 1 — tema aprovado, repositório, diagrama, materiais e prova local** | **Parcial / desconhecido** | Diagrama atualizado no guia de apresentação. Aprovação, URL do repositório correto, lista/esquema da montagem e prova local física de sensor + LED não estão demonstrados. |
| **Etapa 2 — Wi-Fi, servidor, API e validação de rotas** | **Parcial** | AP, página, GETs e três POSTs reais foram comprovados; relatório automatizado salvo. Ainda faltam leituras físicas válidas e comprovação visual do atuador. |
| **Etapa 3 — cliente integrado, estresse/falhas e apresentação** | **Parcial** | Página original do Pipo é a aplicação cliente Web; o ESP32 serve sensor e aceita comandos de LED. Fazer ensaio ativo/prolongado, rede lenta/reconexão, falha/recuperação. |
| **§2.1–2.3 — equipe e participação de todos** | **Não auditável com os arquivos disponíveis** | Regulamento exige equipe de 3–5 ou exceção aprovada e defesa/contribuição individual. Nomes, RAs, tamanho/dispensa da equipe e contribuições não estão preenchidos no projeto. |
| **§6 — GitHub e histórico de commits de todos** | **Pendente nesta cópia** | A pasta NEO-MOVA não contém `.git`. A conta tem um repositório MOVA público, mas sua árvore atual não contém este jogo/firmware Pipo; não foi presumido que seja o destino certo. Vincular ao repositório TDE correto e registrar contribuições verdadeiras; se privado, dar acesso ao professor. Não inventar commits retroativos. |
| **§6.1 — organização do repositório** | **Parcial** | Há separação entre firmware, cliente, scripts e docs, mas não existe repositório Git local nem `.gitignore`; confirmar a estrutura/estado do GitHub. |
| **§6.2 — README completo** | **Parcial** | Resumo/arquitetura agora identificam Pipo e linkam a auditoria; equipe/RA continuam faltando. Falta esquema/foto de pinagem confirmada e vídeo da bancada. |
| **§6.2 — componentes, pinagem e esquema** | **Pendente de montagem** | GPIO13/26/2 são valores reportados, não confirmados na placa física. Adicionar foto/esquema, alimentação, GND, adaptação de ECHO e LED. |
| **§6.2 — API e instruções de execução** | **Parcial** | `docs/API.md` lista as rotas atuais; falta documentação verificada dos comandos POST em bancada, pinagem física e instrução de leitura válida. |
| **§6.2 — vídeo/screenshot** | **Parcial** | [Screenshot do Pipo Web servido pela placa](evidencias/2026-11-19-tde-web/pipo-web-esp32.png) e JSON HTTP guardam prova do cliente/servidor. Falta vídeo da partida com sensor e montagem física. |
| **§7 — relatório técnico no modelo do professor** | **Pendente** | `docs/RELATORIO-RASCUNHO.md` foi atualizado para Pipo e resultados reais, mas o template específico não foi encontrado. Transferir os dados para o modelo oficial e completar identificações/equipe. |
| **§8 — demonstração presencial e defesa individual** | **Pendente de realização** | Mostrar sensor variar, consultar pela rede, comandar LED e responder às perguntas individualmente. Cada integrante precisa explicar sua contribuição real. |
| **§9 — responsabilidade pelo código/IA** | **Ação da equipe** | O regulamento permite auxílio de IA e responsabiliza a equipe por compreender e explicar tudo. Ensaiar `setup()`, servidor, IPs, rotas, leitura e falhas; não atribuir trabalho/commits inexistentes. |
| **§10 — rubrica** | **Sem nota estimável antes da demonstração** | Hardware/Firmware 25%, servidor/protocolos 25%, cliente 15%, repositório 15%, apresentação/defesa 20%. Servidor e cliente têm evidência real; sensor/atuador físico, repositório e defesa dependem de validação/equipe/professor, então não cabe inferir nota numérica. |

## O que já foi demonstrado

- Build simples do servidor Web passou; os números finais de flash/RAM estão no manifesto da refação após compilar.
- A nova rodada verifica `GET /` idêntico byte a byte ao `pipo-entrega-gelada-final.html`, áudio, `/api/sensor`, `/api/status` e screenshot do Chromium.
- O script de bancada envia ligar/desligar/automático ao GPIO; respostas HTTP confirmam estado comandado, não inspeção óptica do LED.
- Sem alvo no feixe, sensor inválido é a resposta correta; a equipe relata validação física anterior. Repetir a demonstração com perna/alvo.

## Ordem recomendada para fechar a conformidade

1. **Registrar o sensor em operação:** durante a demonstração, colocar um alvo no campo de visão, repetir posições e guardar JSON/vídeo mostrando `valido:true` e distância mudando. A leitura inválida mais recente foi feita sem alvo.
2. **Provar a montagem do atuador:** usar os botões do painel, filmar o LED físico real e salvar essa evidência.
3. **Validar ponta a ponta e robustez:** com sensor válido, experimentar a perna; testar perda/retorno de conexão e executar o ensaio prolongado de carga.
4. **Confirmar escopo aprovado:** localizar aprovação do tema e alinhar com o professor qualquer mudança de quebra-blocos para Pipo, conforme a regra de mudança até o fim da Etapa 1.
5. **Fechar entrega acadêmica:** GitHub/histórico real, README e API atualizados, esquema/fotos, relatório no template e ensaio de defesa de cada integrante.

Não dá para afirmar que todos os requisitos foram cumpridos. O servidor, cliente web e comandos HTTP do LED estão demonstrados; a equipe relata que validou o sensor, mas falta salvar evidência da leitura válida. Também restam confirmar o LED montado, teste de estresse, histórico GitHub, metadados da equipe/aprovação e relatório no modelo do professor.
