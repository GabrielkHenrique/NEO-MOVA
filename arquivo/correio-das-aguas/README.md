# NEO MOVA — Correio das Águas

Protótipo local de um jogo de entregas por distância, pensado para migrar as regras para o ESP32. **Esta versão simula sensor, LED e registros. Não se conecta ao hardware.**

## Abrir e jogar

Abra `index.html` no navegador, ou execute:

```bash
bash /home/gabrielhenri/projects/NEO-MOVA/abrir.sh
```

Não precisa instalar bibliotecas, executar Python ou acessar a internet.

1. Clique em **Começar viagem**.
2. Segure **Segure para aproximar**, ou mantenha **Espaço** pressionado fora dos campos. Isso simula 30 cm. Também é possível ajustar o controle deslizante.
3. Com distância entre 10 e 60 cm, o barco anda e entrega cartas automaticamente. Ao soltar, volta a distância do controle deslizante (85 cm inicialmente).
4. Faça cinco entregas e termine o trajeto. Uma viagem em movimento contínuo leva aproximadamente 43 segundos simulados.
5. Experimente pausa, falha do sensor, comandos do LED e download do log.

Quando o controle deslizante já está dentro da faixa, soltar o botão não para o barco: restaura essa distância. Para pará-lo, leve o controle para fora da faixa ou use Pausar.

Os botões Ligar/Desligar colocam o LED em modo manual e pausam uma viagem ativa. Retomar devolve o LED ao modo automático. Uma falha do sensor bloqueia o movimento e apaga o LED automático; o modo manual preserva o último comando.

## Arquivos para estudar

- `index.html`: estrutura da página e textos.
- `estilo.css`: aparência e adaptação ao celular.
- `simulador.js`: leitura simulada, regras, LED, pontuação e logs. Comece por aqui.
- `cenario.js`: formas e projeção em perspectiva; não decide pontuação.
- `pagina.js`: botões, teclado, atualização da tela e exportação.
- `PLANO.md`: decisões, escopo, requisitos e migração para ESP32.
- `tests/simulador.test.cjs`: testes automáticos das regras.

Código novo com comentários em português, sem framework, sem imagens externas e sem dependências. O desenho é pseudo-3D, não um motor de geometria 3D. O MOVA anterior permanece intacto em sua pasta.

## Testes

```bash
cd /home/gabrielhenri/projects/NEO-MOVA
node tests/simulador.test.cjs
node tests/pagina.test.cjs
```

Os testes cobrem presença/ausência, leitura inválida, pausa, início repetido, cinco entregas, reinício, LED manual e limite do log. Não comprovam conexão Wi-Fi, servidor embarcado, sensor ou LED físicos.

## Limitações da prévia

- Toda a simulação executa no navegador. Fechar/recarregar perde sessão e logs.
- Abas em segundo plano podem ter execução reduzida pelo navegador. Tempo e movimento usam passos limitados, sem compensar grandes intervalos.
- Não há chamadas HTTP nem métricas falsas de conexão com ESP32.
- A distância não identifica perna, força, contato no chão ou resultado clínico.
- O arquivo futuro embarcado e seu consumo de flash/RAM ainda precisam ser compilados e medidos.

Detalhes do que foi verificado e limitações do ambiente: [VALIDACAO.md](VALIDACAO.md).
