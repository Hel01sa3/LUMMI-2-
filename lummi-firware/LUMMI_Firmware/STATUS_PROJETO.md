# STATUS DO PROJETO — LUMMI Firmware

## Registro da alteração — 2026-11-27

**Escopo:** corrigir o tratamento do B2 (amarelo / GPIO 33) no Simon Says e uniformizar o processamento dos eventos dos três botões.

### Implementado no código-fonte

- Controle contextual da pressão longa do B2.
- Pressão longa desabilitada durante a partida e na tela de fim de jogo do Simon Says.
- Pressão longa restaurada ao sair da tela de fim de jogo.
- Correção da lógica `Press`/`Click` do Simon Says, que anteriormente retornava antes de processar qualquer `Click`.
- Debounce mantido em 40 ms para os três botões.
- GPIOs preservados: B1=32, B2=33, B3=26; LEDs vermelho=18, amarelo=23, verde=19; OLED SDA=21/SCL=22; buzzer=4.

### Situação de validação

- Revisão estática do fluxo de eventos: realizada.
- Compilação: pendente; `arduino-cli` e Arduino IDE/CLI não estão disponíveis neste ambiente.
- Teste físico dos botões B1, B2 e B3: pendente.
- Regressão da pressão longa do B2 no modo Foco/menu: pendente.

**Status desta correção:** implementada no código-fonte, ainda não validada em hardware. Não considerar o Simon Says concluído até a compilação e os testes físicos.


## Atualização — 2026-11-27 — ritmo e feedback do Simon Says

### Alterações implementadas no código-fonte

- Resposta dos botões processada no evento `Press`, após o debounce de 40 ms, para feedback visual imediato.
- Evento `Click` posterior à soltura é descartado para impedir dupla contagem.
- Adicionada pausa não bloqueante de 1.500 ms entre a apresentação da sequência e a liberação da entrada do jogador.
- Feedback visual de resposta correta ajustado para 250 ms.
- Adicionado estado de transição entre rodadas para preservar o LED da última resposta antes de iniciar a próxima sequência.
- O B2 continua sem emitir `LongPress` durante o Simon e recupera a função nos demais modos.
- GPIOs e debounce preservados.

### Validação desta atualização

- Revisão estática do fluxo `Press`/`Click` e dos estados: realizada.
- Conferência dos GPIOs no `ProjectConfig.h`: realizada; nenhum pino alterado.
- Compilação: pendente.
- Testes físicos dos botões vermelho, amarelo e verde: pendentes.
- Teste visual da pausa de 1.500 ms e permanência do LED da última resposta: pendente.

**Status:** alterações implementadas no código-fonte, ainda não compiladas nem validadas fisicamente.
