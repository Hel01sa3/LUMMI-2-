# CHANGELOG — LUMMI Firmware

## Alteração em 2026-11-27 — tratamento dos botões no Simon Says

- Adicionado controle para habilitar/desabilitar a emissão de `LongPress` do B2 sem remover a função dos demais modos.
- O `MenuManager` desabilita a pressão longa durante a partida e na tela de fim de jogo; restaura a função ao sair dessa tela.
- Corrigido o tratamento de eventos do Simon Says: `Press` registra se a pressão começou durante a reprodução da sequência; `Click` é processado uma única vez apenas quando válido.
- Mantido o debounce compartilhado de 40 ms e o mapa de GPIOs existente.
- Validação pendente: compilação com toolchain Arduino/ESP32 e teste físico dos três botões.


## Alteração em 2026-11-27 — resposta imediata e ritmo do Simon Says

- O Simon Says passa a validar a entrada no evento `Press` (após o debounce), em vez de aguardar a soltura (`Click`), reduzindo a latência percebida nos três botões.
- O `Click` de soltura é consumido e não contabiliza uma segunda resposta.
- Adicionados os estados `PauseBeforeInput` e `RoundTransition`.
- Após a demonstração da sequência, o jogo aguarda 1.500 ms antes de liberar a vez do jogador.
- O feedback do LED após cada resposta correta foi aumentado para 250 ms.
- A próxima rodada só começa depois desse feedback, evitando apagar o LED da última resposta imediatamente.
- Mantidos debounce de 40 ms, GPIOs e controle contextual de LongPress do B2.
- Compilação e testes físicos ainda pendentes.
