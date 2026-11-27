# PLANO DE TESTES — Botões e Simon Says

## Configuração preservada

- B1 vermelho: GPIO 32
- B2 amarelo: GPIO 33
- B3 verde: GPIO 26
- Debounce: 40 ms para os três botões
- Pressão longa do B2 fora do Simon Says: 2.000 ms

## Casos de teste

| ID | Cenário | Procedimento | Resultado esperado | Status |
|---|---|---|---|---|
| BTN-01 | Clique curto B1 no Simon | Aguardar o jogo solicitar entrada e pressionar/soltar B1 conforme a sequência | Uma única resposta; cor reconhecida corretamente | Pendente — hardware |
| BTN-02 | Clique curto B2 no Simon | Aguardar entrada e pressionar/soltar B2 conforme a sequência | B2 reconhecido como botão normal, sem LongPress | Pendente — hardware |
| BTN-03 | Clique curto B3 no Simon | Aguardar entrada e pressionar/soltar B3 conforme a sequência | Uma única resposta; cor reconhecida corretamente | Pendente — hardware |
| BTN-04 | Pressão de botão durante reprodução | Pressionar durante a apresentação da sequência e soltar depois | Essa pressão não deve ser contabilizada como resposta | Pendente — hardware |
| BTN-05 | B2 mantido por mais de 2 s no Simon | Manter B2 pressionado por pelo menos 2 s durante a partida | Nenhum LongPress; resposta não deve ser duplicada | Pendente — hardware |
| BTN-06 | B2 no modo Foco | Fora do Simon, manter B2 pressionado por pelo menos 2 s | Função original de pressão longa continua disponível | Pendente — hardware |
| BTN-07 | Regressão dos modos | Entrar e sair do Simon; testar menu e Foco | Pressão longa desabilitada apenas no contexto do Simon e restaurada ao sair | Pendente — hardware |
| BTN-08 | Repetição de entradas | Realizar cliques curtos repetidos nos três botões | Cada pressão válida gera exatamente uma resposta | Pendente — hardware |

## Critério de aprovação

A correção só poderá ser marcada como validada após compilação bem-sucedida e execução dos testes físicos BTN-01 a BTN-08. Registrar placa utilizada, versão do firmware, resultado observado e eventuais ajustes.


## Testes adicionais — resposta imediata e transições

| ID | Cenário | Procedimento | Resultado esperado | Status |
|---|---|---|---|---|
| SIM-09 | Resposta imediata B1 | Na vez do jogador, pressionar o botão vermelho sem esperar soltá-lo | LED vermelho acende após o debounce; resposta é registrada uma vez | Pendente — hardware |
| SIM-10 | Resposta imediata B2 | Na vez do jogador, pressionar o botão amarelo sem esperar soltá-lo | LED amarelo acende após o debounce; nenhum LongPress no jogo; uma resposta | Pendente — hardware |
| SIM-11 | Resposta imediata B3 | Na vez do jogador, pressionar o botão verde sem esperar soltá-lo | LED verde acende após o debounce; resposta é registrada uma vez | Pendente — hardware |
| SIM-12 | Pausa após MEMORIZE | Observar o fim da última cor da sequência | O jogo aguarda aproximadamente 1.500 ms antes de aceitar entradas | Pendente — hardware |
| SIM-13 | LED da última resposta | Completar corretamente a rodada | LED correspondente permanece visível por aproximadamente 250 ms antes da próxima sequência | Pendente — hardware |
| SIM-14 | Não duplicar resposta | Pressionar e soltar cada botão uma vez | Cada pressão gera somente uma resposta | Pendente — hardware |
| SIM-15 | Pressionar durante sequência/pausa | Pressionar durante MEMORIZE ou durante a pausa de 1.500 ms | Pressão não é aceita como resposta daquela rodada | Pendente — hardware |

**Nota:** a validação final exige compilação bem-sucedida e testes físicos. Os tempos de 1.500 ms e 250 ms são valores iniciais configurados no firmware e podem ser ajustados após avaliação prática.

| SIM-16 | Pressionar B1 e manter | Na vez do jogador, pressionar e manter B1 por mais de 2 s | LED vermelho acende após o debounce, sem aguardar 2 s; somente uma resposta | Pendente — hardware |
