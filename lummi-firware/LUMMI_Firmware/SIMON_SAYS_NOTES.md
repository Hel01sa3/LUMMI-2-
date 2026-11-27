# Simon Says - integracao inicial

## Mapeamento preservado
- B1 (GPIO 32) = botao vermelho -> LED vermelho (GPIO 18)
- B2 (GPIO 33) = botao amarelo -> LED amarelo (GPIO 23)
- B3 (GPIO 26) = botao verde -> LED verde (GPIO 19)
- OLED permanece SDA 21 / SCL 22; buzzer permanece GPIO 4.

## API
- POST `/api/simon/config` com `{"difficulty":"easy|normal|hard"}`
- POST `/api/simon/start` com `{}`
- GET `/api/simon/status`

## Regras implementadas
- Fácil: 2 sinais iniciais, 1200 ms por sinal.
- Normal: 3 sinais iniciais, 850 ms por sinal.
- Difícil: 4 sinais iniciais, 600 ms por sinal.
- O LED fica aceso por 350 ms; o restante do intervalo fica apagado.
- Sem limite de tempo para responder. Cliques iniciados durante a exibicao da sequencia sao descartados, mesmo que o botao seja solto depois.
- Cada sequência completa vale 1 ponto; a próxima rodada acrescenta uma cor.
- Um erro encerra a partida. Recorde único salvo na memória NVS do ESP32.

Os valores de dificuldade acima eram os valores propostos anteriormente e foram usados como parâmetros iniciais no código.
