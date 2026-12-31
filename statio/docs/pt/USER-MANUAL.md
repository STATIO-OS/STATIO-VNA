# Manual do usuário do STATIO VNA

Para STATIO VNA 1.5.0 no DeepVNA 101 (hardware 3.2).

> **Quantos pontos?** A tela mostra 101 pontos em cada varredura, ou 201 se você escolher isso nos Ajustes. Pela USB, um computador pode pedir **até 1001 pontos** em uma varredura com o comando `scan`. Veja a seção 15.

Este manual diz o que fazer, o que você deve ver ao fazer e o que significa quando vê outra coisa. Siga uma vez as seções 1 a 5. Depois, vá direto ao trabalho de que precisa.

Se você é novo com analisadores, ou usa o firmware de fábrica, leia também o [Guia de campo do DeepVNA 101](FIELD-GUIDE.md). Ele cobre os mesmos trabalhos nos dois firmwares.

As telas deste manual são desenhadas pelo próprio código de interface do firmware, no simulador de mesa, com antenas e cabos de exemplo. A disposição é igual à do seu analisador. Os seus números serão diferentes. Os pontos azuis numerados foram acrescentados para este manual. Os decimais são escritos com ponto, como na tela.

*Tradução do manual em inglês. Se houver diferença, vale a versão em inglês. Se encontrar um erro, avise em [Issues](https://github.com/STATIO-OS/STATIO-VNA/issues).*

## Conteúdo

1. [Conheça o analisador](#1-conheça-o-analisador)
2. [Instalar, conferir e voltar atrás](#2-instalar-conferir-e-voltar-atrás)
3. [Primeira vez que liga](#3-primeira-vez-que-liga)
4. [Como se orientar](#4-como-se-orientar)
5. [Calibrar](#5-calibrar)
6. [Conferir uma antena (ANTENA)](#6-conferir-uma-antena-antena)
7. [Teste de cabo](#7-teste-de-cabo)
8. [Varredura de bandas](#8-varredura-de-bandas)
9. [Analisador](#9-analisador), [Teste de filtro](#teste-de-filtro)
10. [Salvar resultados e copiá-los](#10-salvar-resultados-e-copiá-los)
11. [Ajustes](#11-ajustes)
12. [Todas as mensagens e o que fazer](#12-todas-as-mensagens-e-o-que-fazer)
13. [Solução de problemas](#13-solução-de-problemas)
14. [Limites conhecidos da 1.5.0](#14-limites-conhecidos-da-150)
15. [Referência](#15-referência)
16. [Cartão rápido](#16-cartão-rápido)

---

## 1. Conheça o analisador

![Conheça o analisador](../images/photo-home.jpg)

*Segure assim: as portas à esquerda, o botão giratório à direita.*

| Parte | Para que serve |
|---|---|
| PORTA 1 | Envia o sinal de teste e escuta o que volta. Todos os trabalhos de antena e de cabo usam só esta porta. |
| PORTA 2 | Escuta o que passa através. Só é usada para S21, em TESTE DE FILTRO e no Analisador: filtros, atenuadores e amplificadores com atenuação suficiente. |
| Botão giratório | Girar, apertar, segurar. Faz tudo o que a tela de toque faz. |
| Tela de toque | Toque em um quadro, uma linha ou uma tecla. As teclas do teclado numérico respondem assim que são tocadas. Todo o resto responde quando você levanta o dedo. |
| Chave de energia | Liga e desliga. |
| USB-C | Carga, o disco do analisador (seção 2) e o console USB (seção 15). |

### Proteja as portas

- **Nunca transmita para dentro do analisador.** Desconecte primeiro o rádio da linha.
- **Fique longe de outros transmissores.** Uma antena ao lado de outra que transmite pode colocar na porta 1 potência suficiente para danificá-la.
- **Descarregue a estática.** Encoste por um momento o condutor central da linha na malha antes de conectar, principalmente com um fio longo ou com tempo seco e ventoso.
- **Nunca conecte uma antena externa com tempestade por perto.**
- **Gire a porca, não a peça.** Os conectores SMA se gastam quando o pino central gira. Basta apertar com os dedos.

## 2. Instalar, conferir e voltar atrás

### Antes de começar

Baixe de deepelec.com o firmware de fábrica para o hardware 3.2 e guarde. É o seu caminho de volta. Carregue a bateria.

O STATIO VNA guarda ajustes e calibrações em sua própria parte da memória. Ele não grava por cima dos de fábrica.

### Instalar ou atualizar

| Passo | Faça isto | Você deve ver |
|---|---|---|
| 1 | Baixe `update.bin` e `STATIO.LNG` de [Releases](https://github.com/STATIO-OS/STATIO-VNA/releases). | Dois arquivos. `STATIO.LNG` é necessário para usar o analisador em português. |
| 2 | Desligue o analisador. Conecte o USB-C ao computador. | Nada na tela do analisador. |
| 3 | Segure o botão giratório apertado e ligue. | Um novo disco no computador. O analisador mostra a tela do carregador, não a partida normal. |
| 4 | Copie `update.bin` e `STATIO.LNG` para a raiz desse disco. Copie os dois a cada atualização. | A cópia termina. |
| 5 | Ejete o disco no computador. | O disco some. |
| 6 | Desligue e ligue de novo. | A tela escura por um momento, o símbolo STATIO por uns 2.5 segundos e depois a tela inicial. |
| 7 | Gire até SETTINGS e aperte. Na linha LANGUAGE, aperte até aparecer PORTUGUÊS. | A linha de baixo diz FIRMWARE, STATIO VNA 1.5.0. |

**Se nenhum disco aparecer:** o botão não estava apertado antes de ligar, ou o cabo só serve para carregar. Tente de novo com outro cabo.

**Se a linha da versão mostrar o número antigo:** a cópia não terminou antes de desligar. Repita e espere o disco ser ejetado.

**Se a tela ficar escura por mais que alguns segundos, ou mostrar ruído:** volte ao firmware de fábrica. O carregador é um programa separado e uma atualização não mexe nele.

### Voltar ao firmware de fábrica

Siga os mesmos passos com os arquivos do pacote de fábrica, conforme as instruções dele. Seus ajustes e calibrações de fábrica ainda devem estar lá. Se não estiverem, calibre de novo.

## 3. Primeira vez que liga

Isto é o que você vê, em ordem.

| Quando | Você vê | O que significa |
|---|---|---|
| Primeiro momento | A tela escura | Normal. A tela acende quando a imagem de início está pronta. |
| Uns 2.5 s | O símbolo STATIO e "DEEPVNA 101 · HW 3.2", tudo de uma vez | Está iniciando. Aperte o botão para pular. |
| Depois | A tela inicial, com o quadro ANTENA destacado | Pronto. |
| No alto, à direita | Um ponto âmbar e CAL 0 DE 4 FAIXAS | Normal em uma instalação nova. Ainda não há nada calibrado. |
| Na ponta direita | Uma bateria e uma porcentagem | Amarela abaixo de 20 por cento. Vermelha com a palavra CARREGAR abaixo de 10 por cento. Dois traços significam que não há leitura. |

![Primeira vez que liga](images/manual/home-fresh.png)

*A tela inicial em uma instalação nova. O quadro CALIBRAR diz "Nenhuma faixa salva".*

Faça estas três coisas antes de tudo:

1. Gire o botão um clique. O quadro destacado deve andar uma posição para a direita. Se for para a esquerda, abra AJUSTES e mude SENTIDO DO BOTÃO.
2. Abra AJUSTES. Escolha suas unidades e suas cores.
3. Calibre HF COMPLETO, ou a faixa que você mais usa (seção 5).

## 4. Como se orientar

![Como se orientar](images/manual/callout-home.png)

| Marca | O que é |
|---|---|
| 1 | **Calibração.** Na tela inicial e em CALIBRAR, conta as faixas que você salvou, de um total de quatro. Em uma tela de medida, mostra o nome da calibração em uso, ou diz SEM CAL. |
| 2 | **O quadro destacado.** É o que abre quando você aperta. |
| 3 | Um quadro não selecionado. Toque para abrir direto. |
| 4 | **RETOMAR.** Abre ANTENA na última banda usada. |
| 5 | **TELA.** Cada aperto passa para a próxima paleta. De NOITE ou SOL, o primeiro aperto volta à luz normal. |
| 6 | **REGISTRO.** Os nomes dos arquivos salvos (seção 10). |
| 7 | **A linha de ajuda.** Sempre diz o que o botão faz naquele momento. |
| 8 | **VOLTAR, INÍCIO e PAUSA.** Toque neles. PAUSA só aparece nas telas de medida. |
| 9 | **AJUSTES.** Sempre a última tecla (seção 11). |

### O botão giratório

| Faça isto | Acontece isto |
|---|---|
| Girar | Move o destaque: primeiro pelos quadros ou linhas, depois pelas teclas à direita |
| Apertar | Abre ou muda o item destacado |
| Segurar cerca de 1 segundo e soltar | Voltar, ou cancelar |
| Segurar cerca de 2.5 segundos e soltar | Tela inicial |
| Aperto duplo | Congela a varredura. Outro aperto duplo a faz continuar |

Depois de um aperto, o analisador espera cerca de um terço de segundo, caso venha um segundo aperto. É normal uma pequena pausa antes de uma tecla agir. Com BIPE DAS TECLAS ligado, você ouve um bipe quando segurou o bastante para voltar e outro, mais grave, quando já basta para a tela inicial.

### Congelar a varredura

Dê um aperto duplo em ANTENA, TESTE DE CABO ou ANALISADOR. Você vê VARREDURA EM PAUSA e depois uma etiqueta laranja PAUSA no alto. A leitura fica parada enquanto você anota ou desce da torre. Com outro aperto duplo você vê VARREDURA EM CURSO.

**Se uma leitura não muda quando você mexe na antena, procure primeiro a etiqueta PAUSA.**

A varredura também espera enquanto o teclado, a lista de bandas ou qualquer outra caixa está aberta na tela. Isso é normal e a etiqueta PAUSA não aparece. Ela continua sozinha quando a caixa se fecha.

### Digitar um número

![Digitar um número](images/manual/keypad.png)

Qualquer tecla que contenha um número abre este teclado.

1. Leia à esquerda AGORA (o valor em uso) e FAIXA (o que ele aceita).
2. Digite os números.
3. Aperte uma unidade: **kHz** ou **MHz**, ou então **cm**, **m** ou **ft**. Isso já grava o valor. Não há mais nada para apertar.

OK aceita o número na unidade mostrada depois de AGORA. APAGAR apaga um dígito e LIMPAR apaga todos. CANCELAR deixa o valor antigo como estava.

Se o valor estiver fora dos limites, você ouve um bipe grave e vê FAIXA com os limites. O teclado continua aberto para você corrigir.

**Para ajustar um valor aos poucos:** dê um aperto duplo com o teclado aberto. Abre-se uma caixa pequena com o valor e os tamanhos de PASSO. Gire para mudar, aperto duplo para o próximo tamanho de passo, aperte para confirmar, segure para cancelar.

### Escolher uma banda

![Escolher uma banda](images/manual/band-list.png)

BANDA, em ANTENA, abre esta lista. Gire até uma banda e aperte, ou toque nela. À direita aparece CAL ou SEM CAL para cada banda, assim você sabe antes de sair se ainda precisa calibrar.

## 5. Calibrar

A calibração ensina ao analisador como são um aberto, um curto e 50 ohms na ponta do seu cabo. Tudo o que você mede depois parte desse ponto. Sem ela, uma leitura pode estar muito errada e ainda parecer verdadeira.

### Qual faixa escolher

| Faixa | Cobre | Use para |
|---|---|---|
| HF COMPLETO | 1 a 60 MHz | De 160 a 6 metros, e PX (CB) |
| VHF / UHF | 100 a 500 MHz | 2 m, 1.25 m, 70 cm, banda aérea, MURS, marítima, GMRS, LoRa 433 |
| LORA / 33CM | 400 a 950 MHz | 33 cm, LoRa 868 e 915 |
| 23CM | 1200 a 1350 MHz | 23 cm |
| SÓ ESTA BANDA | A banda escolhida em ANTENA, mais a margem que ela varre de cada lado | A leitura de antena mais precisa em uma só banda |
| ESTA VARREDURA | O início e o fim definidos em ANALISADOR | TESTE DE CABO, e tudo o que não cabe nas outras faixas |
| FAIXA LIVRE | Um início e um fim que você digita | Qualquer faixa que as outras não cobrem |

Cada faixa salva é usada em toda varredura que caiba dentro dela. Quando mais de uma serve, o analisador pega a mais estreita. Você não precisa escolher.

**SÓ ESTA BANDA** segue a banda escolhida em ANTENA. Escolha a banda lá primeiro e depois calibre. A linha mostra a faixa que será coberta: para 20M, de 13.830 a 14.520 MHz. Depois, no alto de ANTENA aparece CAL 20M. Ela guarda uma banda por vez, então fazer em outra banda substitui a primeira.

**FAIXA LIVRE** pede o início, depois o fim, e vai direto para o aberto. Use números um pouco além do que você vai medir. Depois de salva, PRÓXIMO abre o Analisador nessa faixa. FAIXA LIVRE e ESTA VARREDURA usam o mesmo lugar na memória: fazer uma substitui a outra.

> **Vem da 1.4.3 ou anterior?** Uma calibração SÓ ESTA BANDA feita com uma versão mais antiga termina nas bordas da banda e não cobre a varredura. Refaça uma vez. Suas outras faixas salvas não são afetadas por essa mudança.

> **Atualizando da 1.4.9 ou anterior?** Se você calibrou com ADICIONAR PASSANTE em SIM, refaça essa calibração uma vez. As versões anteriores podiam mostrar a perda através de um dispositivo com erro de até cerca de 1 dB. As leituras de antenas e cabos não mudam.

### Onde calibrar

Calibre no ponto onde será conectado o que você vai medir.

- Para medir uma antena no ponto de alimentação com um cabo curto: coloque o aberto, o curto e a carga na **ponta distante do cabo curto**.
- Para medir o sistema inteiro, linha e antena juntas: coloque-os **direto na porta 1**, ou na ponta do cabo curto que vai para a linha.

Se a peça de calibração e o cabo não se encaixarem, use o adaptador fêmea-fêmea do kit e mude o mínimo possível para a medida.

### Passo a passo

Abra CALIBRAR no Início. Deixe ADICIONAR PASSANTE e ADICIONAR ISOL. em NÃO, a menos que vá medir S21 (veja abaixo). Depois comece uma faixa:

- **Com o botão:** gire até a faixa e aperte.
- **Com o dedo:** toque na faixa uma vez para destacá-la, confira se é a que você quer e toque de novo para começar.

![Passo a passo](images/manual/cal-fresh.png)

| Passo | Você vê | Você faz | Depois vê |
|---|---|---|---|
| 1 | ABERTO, NA PORTA 1 | Rosqueie o aberto. Aperte. | MEDINDO, um bipe curto e CURTO |
| 2 | CURTO, NA PORTA 1 | Troque pelo curto. Aperte. | MEDINDO, um bipe curto e CARGA |
| 3 | CARGA, NA PORTA 1 | Troque pela carga de 50 ohms. Aperte. | MEDINDO, um bipe mais longo e um sinal verde de confirmação |
| 4 | CALIBRAÇÃO SALVA, com a faixa e seus limites | Aperte PRÓXIMO para ANTENA, ou OUTRO para a próxima faixa. | A barra de cima agora diz CAL e o nome da faixa |

![Passo a passo](images/manual/cal-attach-open.png)

*Passo 1. A seta mostra qual porta. As três caixas de baixo mostram em que ponto você está.*

![Passo a passo](images/manual/cal-done.png)

*Pronto. Se você não vê o sinal verde, nada foi salvo.*

Enquanto disser MEDINDO, não encoste no cabo. A calibração fica salva no analisador e continua lá depois de desligar.

### O que significam os desenhos das peças

![O que significam os desenhos das peças](images/manual/cal-parts.png)

| Desenho | Peça |
|---|---|
| Tampa escura e estreita | ABERTO |
| Tampa clara, da largura do conector | CURTO |
| Bloco escuro e alto com um 50 | CARGA, 50 ohms |
| Cabo curvo entre as duas portas | PASSANTE |

O nome aparece ao lado de cada desenho. As cores mudam com a paleta. As formas não.

| Tela | O desenho mostra |
|---|---|
| Esperando você | A peça a colocar, acima da porta e com uma seta |
| MEDINDO | A peça que foi pedida |
| PADRÃO ERRADO, nome em vermelho | A peça que o analisador acha que está na porta. A que ele quer aparece depois de ESPERADO. |
| PADRÃO ERRADO, NADA | As portas vazias. O cabo passante não foi encontrado. |

O desenho não é uma foto do seu kit. **Confira a marcação na própria peça.**

### Quando avisa que a faixa não combina

O analisador lembra a última varredura feita em uma tela de medida. Se a faixa escolhida não a cobre, ele avisa:

| Você vê | Quando |
|---|---|
| NÃO COBRE SUA ÚLTIMA VARREDURA | No primeiro toque na faixa |
| NÃO É SUA ÚLTIMA VARREDURA, e as frequências que ficam de fora | No passo 1, antes de colocar o aberto |

![Quando avisa que a faixa não combina](images/manual/cal-warn-step.png)

*A última medida foi em 20 metros e foi escolhida VHF / UHF. Essa calibração não serviria em 20 metros.*

É só um aviso. Se você vai medir outra coisa, siga em frente. Se queria calibrar para o que acabou de medir, segure o botão para cancelar e escolha uma faixa que cubra isso. Depois de TESTE DE CABO, espere o aviso nas faixas padrão e use ESTA VARREDURA (seção 7).

### Quando recusa uma peça

O analisador compara cada peça com as anteriores. Se a peça errada está na porta, ele avisa.

![Quando recusa uma peça](images/manual/callout-calibrate.png)

| Marca | O que é |
|---|---|
| 1 | Um desenho da peça que ele acha que está na porta |
| 2 | PADRÃO ERRADO, em vermelho |
| 3 | O que ele vê: aqui, um aberto |
| 4 | O que ele esperava e o que fazer |
| 5 | A leitura sem correção. Útil para relatar um problema. |
| 6 | O passo em que você está |
| 7 | **MEDIDA.** Troque a peça e aperte aqui para tentar de novo. |
| 8 | **USAR ASSIM.** Mantém a leitura como está. Não aparece no passo CARGA quando ele vê um aberto ou um curto. |
| 9 | **REFAZER.** Volta um passo. |

Uma recusa quase sempre significa que a peça anterior ainda está lá, que a peça está frouxa ou que está danificada. Aperte-a e tente de novo antes de escolher USAR ASSIM. Se a sua carga é recusada sempre, desconfie da carga.

A primeira peça também é conferida. Um curto ou uma carga no passo ABERTO é recusado. Uma porta sem nada parece quase igual ao aberto, então o analisador não consegue avisar se você esqueceu de colocá-lo. **Olhe antes de apertar.**

Aqui podem aparecer outras duas mensagens:

- **VERIFIQUE A CARGA, NÃO É 50 OHMS EM TUDO.** A carga está boa em quase toda a faixa e ruim perto das frequências mostradas. Aperte-a ou tente outra. Se escolher USAR ASSIM, não confie nas leituras perto dessas frequências.
- **PADRÃO ERRADO NO PASSO 1.** A carga estava colocada no passo ABERTO. Aperte o botão para voltar e refazer esse passo.

### Confirme que funcionou

Faça isso sempre. Leva dez segundos.

1. Deixe a carga no lugar. Aperte PRÓXIMO. Em ANTENA, o número grande deve estar muito perto de 1.00, com o aviso amarelo RESPOSTA PLANA. Com uma carga, esse aviso está certo.
2. Tire a carga. O número deve ir para >10 e deve aparecer o aviso vermelho SEM CARGA.

Se a carga não der uma leitura perto de 1.00, calibre de novo.

### Calibrar para S21

Coloque ADICIONAR PASSANTE em SIM antes de escolher a faixa. Você ganha um quarto passo, PASSANTE, CABO DA PORTA 1 À 2: ligue as duas portas com os cabos e adaptadores que vai usar no teste. Se tiver uma segunda carga de 50 ohms, coloque-a na porta 2 durante o passo CARGA. Se não, deixe a porta 2 vazia.

**ADICIONAR ISOL.** é para leituras muito baixas, como o quanto um filtro bloqueia. Mede o pequeno sinal que vaza da porta 1 para a porta 2 dentro do analisador e o retira de cada leitura S21. Ao ligar, ADICIONAR PASSANTE liga também, e surge mais um passo, ISOLAÇÃO, depois de CARGA: ponha uma carga de 50 ohms em cada porta. Se você só tem uma, deixe-a na porta 1 e a porta 2 vazia. Para uma olhada rápida em um filtro, pode deixar desligado.

![ISOLAÇÃO](images/manual/cal-isolation.png)

*O passo de isolação, com uma carga em cada porta.*

### Quando refazer

- Você trocou o cabo curto ou acrescentou um adaptador.
- O analisador passou de um carro quente para um campo frio.
- A carga não dá mais uma leitura perto de 1.00.
- Você precisa de uma frequência que nenhuma das suas faixas salvas cobre.

## 6. Conferir uma antena (ANTENA)

Serve para responder a uma pergunta: esta antena é boa nesta banda?

1. Desconecte o rádio da linha. Conecte a linha à porta 1.
2. Abra ANTENA e escolha BANDA.
3. Confira se a barra de cima diz CAL, e não SEM CAL.
4. Leia a etiqueta no alto à direita do gráfico e depois o número grande.

![Conferir uma antena (ANTENA)](images/manual/callout-antenna.png)

| Marca | O que é | O que você quer ver |
|---|---|---|
| 1 | A calibração em uso | CAL e o nome de uma faixa |
| 2 | **ROE NO MÍNIMO.** A ROE mais baixa da varredura, com uma palavra embaixo. | BOM CASAMENTO até 1.5, UTILIZÁVEL até 2.0, ROE ALTA acima de 2.0 |
| 3 | **MÍNIMO.** A frequência da ROE mais baixa. | Perto de onde você opera |
| 4 | **Z.** A impedância no mínimo: resistência e depois reatância. | Perto de 50 e +j0 |
| 5 | **LB 2:1.** Quanto espectro fica abaixo de 2:1. | O bastante para a parte da banda que você usa |
| 6 | **BORDAS.** A ROE no começo e no fim da banda. | Abaixo do seu limite |
| 7 | O conselho para a sua frequência-alvo | PRONTA |
| 8 | **O veredito,** conforme o seu limite de ROE | OK <= 2.0 |
| 9 | O seu limite de ROE, como linha vermelha tracejada | A curva abaixo dela |
| 10 | O mínimo na curva | |
| 11 | T, a sua frequência-alvo | O mínimo perto desta linha |
| 12 | As bordas da banda. A banda é a parte sombreada entre as duas linhas pontilhadas. | |
| 13 | As teclas | |

### Ler o veredito

| Etiqueta | Significado |
|---|---|
| Verde, OK <= 2.0 | A banda inteira está no limite ou abaixo |
| Amarela, 61% <= 2.0 | Metade da banda ou mais está abaixo do seu limite |
| Vermelha, 27% <= 2.0 | Menos da metade da banda está abaixo do seu limite |
| Vermelha, FALHA <= 2.0 | Nenhuma parte da banda está abaixo do seu limite |

Um mínimo ótimo ainda pode ser reprovado. O número grande é o melhor ponto da varredura. A etiqueta é a banda inteira. Uma antena que lê 1.06 em 14.000 MHz pode passar de 2.0 na parte alta da banda.

Se LB 2:1 começa com >, a largura de banda sai da varredura e o valor real é maior.

### Os gráficos

Aperte VISTA para passar de um para outro.

| Vista | O que mostra | Como é uma boa antena |
|---|---|---|
| SWR | A ROE conforme a frequência. A escala cresce sozinha quando a ROE é alta. | Um vale dentro da banda, abaixo da linha vermelha |
| RL | A perda de retorno em dB. A linha vermelha tracejada é ROE 2:1. | Um entalhe fundo, bem abaixo da linha vermelha |
| R+JX | Resistência e reatância, de -150 a 150 ohms | No mínimo, resistência perto de 50 e reatância cruzando o zero |
| SMITH | A carta de Smith. A parte clara da curva é a sua banda e o círculo tracejado é ROE 2:1. | A parte clara dentro do círculo tracejado |

| | |
|---|---|
| ![RL](images/manual/ant-rl.png) | ![Smith](images/manual/ant-smith.png) |
| *Vista RL. O entalhe coincide com o mínimo.* | *Vista SMITH. A banda fica dentro do círculo 2:1.* |

### Avisos sobre o gráfico

| Aviso | O que você está vendo | Faça isto |
|---|---|---|
| SEM CARGA, vermelho | A porta 1 está aberta | Confira o conector, a linha e o ponto de alimentação. Normal sem nada conectado. |
| CURTO, vermelho | O central e a malha se tocam | Procure um fio solto da malha em um conector, ou água na linha. Algumas antenas são um curto em corrente contínua por projeto, mas não devem aparecer como curto na própria banda. |
| RESPOSTA PLANA, amarelo | Quase a mesma ROE baixa em toda parte | Normal com uma carga fantasma. Com uma antena, desconfie de uma linha com muita perda. |
| SEM CAL, amarelo | Nenhuma calibração salva cobre esta varredura | Calibre a faixa que contém esta banda |
| CAL RUIM, vermelho | Uma leitura que nenhuma antena pode dar | Refaça a calibração e confira cada peça |

| | |
|---|---|
| ![SEM CARGA](images/manual/ant-open.png) | ![RESPOSTA PLANA](images/manual/ant-load.png) |
| *Nada conectado.* | *Uma carga de 50 ohms. É a imagem que você quer logo depois de calibrar.* |

### Ajustar a antena

A última VISTA, AJUSTE, transforma o mínimo em um comprimento. Defina isto primeiro:

- **ALVO MHZ:** onde você quer a ROE mais baixa. Precisa estar dentro da banda.
- **COMPR. DO LADO** ou **ELEMENTO:** meça o elemento de verdade; em um dipolo, um lado. O analisador só parte de uma estimativa. O conselho é calculado com este número, então um comprimento errado dá um conselho errado.
- **ANTENA:** DIPOLO, VERTICAL (ou um fio cortado na ponta) ou TELESC.. Esta tecla ocupa o lugar de LIMITE enquanto você está nesta vista.

![Ajustar a antena](images/manual/callout-trim.png)

| Marca | O que é |
|---|---|
| 1 | A resposta: LONGA DEMAIS, CURTA DEMAIS, PRONTA ou VERIFICAR |
| 2 | Onde fazer a mudança. Em um dipolo é em **cada** lado. |
| 3 | Quanto é preciso para levar o mínimo ao alvo |
| 4 | A menor mudança que deixa o alvo abaixo do seu limite |
| 5 | O seu alvo |
| 6 | A janela verde: onde a ROE já está abaixo do seu limite |
| 7 | O mínimo atual |
| 8 | O tipo de antena |

**Vá aos poucos.** Faça a menor das mudanças oferecidas, coloque a antena de volta onde estava, meça de novo e repita. Sempre dá para cortar mais. O conselho supõe que a frequência acompanha exatamente o comprimento. Bobinas de carga, metal próximo e altura do solo alteram isso, então os cortes seguintes podem mover o mínimo mais ou menos que o primeiro.

Se ele diz que o casamento exige trabalho no ponto de alimentação, o próprio mínimo está acima do seu limite. Mudar o comprimento move o mínimo, mas não o deixa mais fundo.

O comprimento e o alvo da banda em uso são lembrados depois de desligar.

## 7. Teste de cabo

Dois trabalhos: achar onde um cabo está ruim e saber quanto sinal ele perde.

### Achar uma falha

1. Desconecte a ponta distante do cabo da antena ou do rádio. Deixe-a aberta.
2. Conecte a ponta próxima à porta 1.
3. Abra CABO. Aperte CABO até mostrar o seu tipo de cabo.
4. Aperte TRECHO e digite uma distância um pouco maior que o cabo.
5. Leia o gráfico da esquerda para a direita.

![Achar uma falha](images/manual/callout-cable.png)

*Um RG-58 de 18.3 metros com uma emenda ruim a 7.4 metros. A ponta distante está aberta.*

| Marca | O que é |
|---|---|
| 1 | **PIOR FALHA.** A distância da reflexão mais forte. **Com a ponta distante aberta, normalmente é o fim do cabo, e não uma falha.** |
| 2 | A força dela, como perda de retorno. Um número **menor** é uma reflexão **maior**. |
| 3 | As três reflexões mais fortes, a mais próxima primeiro |
| 4 | **RES.** Duas falhas mais próximas que isto parecem uma só. É cerca de 1.2 por cento do trecho. |
| 5 | O conector no analisador |
| 6 | A emenda ruim |
| 7 | A ponta distante, aberta |
| 8 | A linha de 20 dB. Um pico acima dela merece atenção. |
| 9 | As teclas |

Em um cabo **bom** você deve ver um só pico alto, no comprimento do cabo, e nada acima da linha amarela antes dele.

![Achar uma falha](images/manual/cable-dtf.png)

*Um cabo bom. F2 é a ponta aberta. F1 e F3, coladas no pico grande a 37 dB, são efeito do cálculo e não falhas. Ignore marcas coladas em um pico muito mais alto.*

| Você vê | O que significa |
|---|---|
| Um pico no comprimento certo | O cabo está bom |
| Um pico, a uma distância menor que o cabo | O cabo está rompido ou em curto nessa distância |
| Um pico no meio do caminho, além do final | Uma emenda, um conector, um amassado ou água nessa distância |
| Um pico bem no zero | O conector do lado do analisador |
| O fim na distância errada, em um cabo que você sabe que está bom | O tipo de CABO escolhido está errado |
| Nenhum fim | TRECHO é menor que o cabo, ou ainda há algo conectado na ponta distante |

**Não sabe o tipo do cabo?** Meça um pedaço do mesmo cabo com comprimento conhecido e escolha o tipo que põe o fim no lugar certo. O tipo define o fator de velocidade, que transforma tempo em distância.

### Medir a perda

1. Deixe a ponta distante **aberta** ou coloque nela um **curto**. Nada mais.
2. Aperte VISTA até dizer PERDA.

![Medir a perda](images/manual/cable-loss.png)

O número grande é a perda em um só sentido, perto de 14.2 MHz. Fica amarelo acima de 1.5 dB e vermelho acima de 3 dB. O gráfico mostra a perda de 1 a 500 MHz. Um cabo bom sobe em uma curva suave.

| Você vê | O que significa |
|---|---|
| Uma curva suave que sobe com a frequência | Normal |
| Ondulação forte | Um conector ou emenda reflete, ou a calibração não cobre esta varredura |
| Muito mais perda que o valor do fabricante | Cabo velho, molhado ou de outro tipo |
| Uma perda enorme com carga ou antena na ponta | Não é uma leitura do cabo. A ponta distante deve estar aberta ou em curto. |

### Calibrar para trabalho com cabos

As faixas padrão não cobrem as varreduras de TESTE DE CABO. Use ESTA VARREDURA. A única exceção é FALHAS com um trecho muito longo: a partir de uns 190 metros, HF COMPLETO cobre com qualquer cabo da lista.

1. Em ANALISADOR, coloque INÍCIO MHZ em 1 MHz e FIM MHZ em 500 MHz.
2. Abra CALIBRAR, escolha ESTA VARREDURA e faça aberto, curto e carga.

FAIXA LIVRE faz o mesmo sem passar pelo Analisador: escolha-a em CALIBRAR e digite 1 MHz, depois 500 MHz.

Isso cobre PERDA, e cobre FALHAS com um trecho de 25 metros ou mais em qualquer cabo da lista. Com trechos mais curtos a varredura vai mais alto. Coloque FIM MHZ pelo menos no valor desta tabela:

| Trecho | RG-58, RG-213 | RG-316 | RG-8X | LMR-240 | LMR-400 | 1/2 Heliax |
|---|---|---|---|---|---|---|
| 10 m (33 ft) | 830 | 870 | 980 | 1050 | 1070 | 1100 |
| 15 m (49 ft) | 555 | 580 | 655 | 705 | 710 | 735 |
| 25 m (82 ft) | 335 | 350 | 395 | 425 | 430 | 445 |
| 50 m (164 ft) | 170 | 180 | 200 | 215 | 215 | 225 |
| 100 m (328 ft) | 85 | 90 | 100 | 110 | 110 | 115 |

*FIM MHZ, em MHz.*

**Até fazer isso, espere ver SEM CAL aqui.** A etiqueta no alto segue a varredura de cabo que está na tela e, com trechos normais, nenhuma faixa padrão a cobre. Quando ESTA VARREDURA cobre, a etiqueta diz CAL ESTA VARREDURA. Se voltar para SEM CAL depois de mudar TRECHO, CABO ou VISTA, a nova varredura vai mais alto que a sua calibração. Mostra CAL FAIXA LIVRE se você digitou a faixa, ou se o início ou o fim do Analisador mudou desde então.

A distância até uma falha é útil mesmo sem calibração. A perda não.

## 8. Varredura de bandas

Uma olhada em todas as bandas de um grupo. Boa para uma antena multibanda, ou para uma antena da qual você não sabe nada.

![Varredura de bandas](images/manual/callout-scan.png)

| Marca | O que é |
|---|---|
| 1 | A banda. Aperte uma linha para abri-la em ANTENA. |
| 2 | Uma barra para a melhor ROE. Quanto mais longa, melhor. |
| 3 | A melhor ROE. Verde até 1.5, amarelo até 2.0, vermelho acima. |
| 4 | Onde ela foi encontrada |
| 5 | Quanto da banda está abaixo do seu limite |
| 6 | O tracinho vertical em cada barra é o seu limite |
| 7 | As teclas: GRUPO (HF, VHF/UHF, SERVIÇOS, LORA), REPETIR e LIMITE |

As linhas se preenchem de cima para baixo e você ouve um bipe no fim. REPETIR diz VARRENDO enquanto trabalha. Varre uma vez e para, então aperte REPETIR depois de mudar algo.

**Leia os dois números.** A varredura olha um pouco além das bordas de cada banda. Na imagem, 60M tem a melhor ROE em 5.471 MHz, que fica acima da banda. O 0% ao lado diz que a banda em si não serve.

**A etiqueta no alto.** Durante a varredura, mostra a calibração da banda que está sendo medida. No fim, só mostra uma calibração se uma faixa salva cobre o grupo inteiro, como CAL HF COMPLETO. Os grupos VHF/UHF e SERVIÇOS são largos demais para uma só faixa padrão, então terminam em SEM CAL mesmo que todas as bandas estivessem calibradas. Para uma banda, aperte a linha dela e leia a etiqueta em ANTENA.

## 9. Analisador

A tela de uso geral: qualquer início, qualquer fim, três marcadores.

![Analisador](images/manual/callout-analyzer.png)

| Marca | O que é |
|---|---|
| 1 | O que é medido, o formato, a faixa e o número de pontos |
| 2 | Em SWR, a linha tracejada é 2:1 |
| 3 | Um marcador na curva |
| 4 | As leituras dos marcadores. A frequência está à direita. O que está em uso é mais claro. |
| 5 | **MEDIDA.** S11 ou S21 |
| 6 | **FORMATO.** LOG MAG, SWR, SMITH, FASE ou R+JX |
| 7 | **INÍCIO MHZ** e **FIM MHZ.** Depois do início, o teclado passa direto para o fim. |
| 8 | **MARCADOR** escolhe M1, M2 ou M3. **MOVER** o desloca. |

### S11: o que volta

| Formato | Escala | Como é um bom resultado |
|---|---|---|
| LOG MAG | 0 a -40 dB | Um entalhe fundo. 0 dB significa que voltou tudo. |
| SWR | 1 a 10 | Um vale abaixo da linha tracejada |
| SMITH | A carta, com a impedância, a ROE, a perda de retorno, a reflexão e o L ou C em série do marcador | O marcador perto do centro |
| FASE | -180 a 180 graus | Gira ao passar pelo mínimo. Um salto de -180 a 180 é a escala dando a volta, não uma falha. |
| R+JX | Resistência e reatância, de -150 a 300 ohms. A linha pontilhada é o zero. | No mínimo, resistência perto de 50 e reatância cruzando o zero |

![S11: o que volta](images/manual/na-smith.png)

*SMITH. O painel da direita é do marcador em uso. L SÉRIE ou C SÉRIE é o que seria preciso cancelar para levar a reatância a zero.*

### S21: o que passa através

1. Aperte MEDIDA. Você vê CONECTE O DISPOSITIVO DA PORTA 1 À 2.
2. **A faixa pula para 100 a 200 MHz.** Defina de novo INÍCIO MHZ e FIM MHZ para o seu dispositivo.
3. Conecte o dispositivo entre as portas.

![S21: o que passa através](images/manual/na-s21.png)

*Um filtro passa-faixa de 2 metros. M1 acha sozinho o ponto mais alto: 1.2 dB de perda em 146 MHz. O ruído perto de -70 dB dos dois lados é o mais baixo a que este exemplo chega.*

O alto do gráfico, 0 dB, significa que nada se perde. Antes de confiar em um número, ligue os dois cabos diretamente: a curva deve ficar em 0 dB. Se não ficar, calibre com ADICIONAR PASSANTE em SIM.

Não conecte a saída de um amplificador à porta 2 sem atenuação suficiente no meio. Ao voltar para S11, a faixa fica de 1 a 60 MHz.

### Marcadores

- M1 começa em AUTO e segue a melhor ROE, ou o ponto mais alto em S21. M2 e M3 começam em um quarto e três quartos da varredura.
- Para mover um: aperte MARCADOR para escolhê-lo, aperte MOVER e gire. O valor aparece em uma faixa abaixo do gráfico, para que a curva continue visível. A curva fica parada enquanto você gira. Aperte para confirmar e a varredura continua.
- Depois de movido, o marcador fica nessa frequência. Para voltar os três para AUTO, aperte MEDIDA duas vezes. Isso também restaura a faixa.

![Marcadores](images/manual/na-marker.png)

### Acima de 810 MHz

Uma etiqueta amarela indica o 5º harmônico. O analisador trabalha com um sinal bem mais fraco, então a curva é mais irregular. Confie na forma e tenha cuidado com diferenças pequenas.

INÍCIO MHZ, FIM MHZ e os marcadores voltam aos valores iniciais ao desligar.

### Teste de filtro

Responde a uma pergunta: o que este filtro deixa passar e o que ele bloqueia? Abra com o quadro TESTE DE FILTRO no Início.

1. Calibre uma faixa que contenha o filtro, com ADICIONAR PASSANTE em SIM (seção 5).
2. Conecte o filtro entre a porta 1 e a porta 2.
3. Ajuste INÍCIO MHZ e FIM MHZ de modo a mostrar o que ele deixa passar e o que bloqueia. Começa em 1 a 60 MHz.
4. Leia o nome do filtro e depois os números abaixo.
5. Aperte ZOOM para ajustar o gráfico ao filtro. Aperte de novo para voltar.

![Teste de filtro](images/manual/filter-check.png)

*Um filtro passa-banda de 2 metros. A curva clara é S21, o que passa. A fina é S11, o que volta.*

| Leitura | O que indica |
|---|---|
| dB PERDA MÍNIMA | A perda onde passa melhor. Verde até 1 dB, amarelo até 3 dB, vermelho acima. |
| INFERIOR MHz, SUPERIOR MHz, CORTE MHz | Onde perde 3 dB a mais que no melhor ponto |
| LARGURA MHz, CENTRO MHz | A distância entre as duas bordas e o meio |
| -20 dB EM, LARGURA 20 dB | Onde bloqueia 99 por cento da potência |
| A 2X CORTE, A MEIO CORTE | Quanto caiu no dobro do corte (passa-baixa) ou na metade (passa-alta) |
| FUNDO EM, PROFUNDIDADE | Em um notch: onde bloqueia mais e quanto |
| ROE NO MARCADOR | O casamento que o rádio vê. Use MARCADOR para ler qualquer frequência. |

O analisador descobre sozinho se o filtro é PASSA-BAIXA, PASSA-ALTA, PASSA-BANDA ou NOTCH. Se errar, em geral porque a varredura mostra só parte do filtro, escolha você mesmo TIPO DE FILTRO.

SALVAR grava um arquivo `.s2p` com S11 e S21. O analisador mede em um só sentido, por isso S12 e S22 são zeros no arquivo.

## 10. Salvar resultados e copiá-los

ANTENA, TESTE DE CABO e TESTE DE FILTRO têm a tecla SALVAR. O Analisador não.

1. Aperte SALVAR. Você vê SALVO e um nome, por exemplo SALVO ANT-20M-004. Os resultados de cabo também começam com ANT, seguido do tipo de cabo. Caracteres que não cabem em um nome de arquivo viram um hífen, então 1/2 HELIAX é salvo como ANT-1-2-HELI-005.
2. Abra REGISTRO na tela inicial para ver os nomes dos arquivos salvos. A lista mostra os nove primeiros. É só uma lista. Apertar uma linha não faz nada.

![Salvar resultados e copiá-los](images/manual/saved.png)

Para copiar os arquivos para um computador, siga os mesmos passos de uma atualização: desligue, conecte o USB-C, segure o botão giratório e ligue. Os arquivos `.s1p` estão no disco. São arquivos Touchstone comuns, que a maioria dos programas de analisador e de antena abre, e contêm a varredura completa: 101 ou 201 pontos de S11.

**Anote o que você mediu.** O analisador não põe data, hora nem notas no arquivo.

**Copie com frequência.** Cada arquivo novo recebe o número seguinte ao mais alto do disco, e salvar nunca substitui um arquivo que já existe. Você pode apagar os que quiser, em qualquer ordem.

## 11. Ajustes

![Ajustes](images/manual/settings.png)

Aperte uma linha para mudá-la. Cada mudança é salva na hora.

| Linha | Opções | Notas |
|---|---|---|
| IDIOMA | English, Español, Deutsch, Français, 中文, 日本語, Italiano, Português | Todos menos o inglês precisam de `STATIO.LNG` no disco |
| CORES | Field, Desert, Woodland, Navy, Urban, Daylight, Nebula, Signal | Só muda a aparência |
| LUZ | NORMAL, NOITE, SOL | NOITE é vermelho fraco e preserva a sua visão noturna. SOL é preto no branco, para luz forte. |
| UNIDADES | METROS, CM, MM, PÉS | Comprimentos e distâncias. Com MM, TESTE DE CABO mostra centímetros, porque não enxerga mais fino que isso. |
| CABO PADRÃO | Sete tipos | É a mesma escolha que CABO em TESTE DE CABO |
| SENTIDO DO BOTÃO | NORMAL, INVERTIDO | Se o destaque anda ao contrário |
| BIPE DAS TECLAS | SIM, NÃO | |
| PONTOS | 101, 201 | 201 dá mais detalhe e cada varredura leva o dobro do tempo. A varredura de bandas usa sempre 101. Pela USB dá para ter até 1001 (seção 15). |
| LIMITE DE ROE | 1.1 a 5.0 | A linha entre aprovado e reprovado. É o mesmo limite em todas as telas. |

PADRÕES restaura cores, luz, unidades, cabo, botão, bipe, pontos e limite. Não mexe no idioma nem nas calibrações.

| | |
|---|---|
| ![NOITE](images/manual/night.png) | ![SOL](images/manual/sun.png) |
| *NOITE* | *SOL* |

### Calibração do toque

Faça isto se o toque cair ao lado da tecla desejada. Abra os Ajustes, aperte TOQUE, CALIBRAR e toque no centro de cada uma das quatro cruzes com uma caneta, ou com a ponta do dedo se não tiver. A caneta é mais precisa. Depois toque em uma quinta cruz para conferir. Se um toque errar, a tela pede só essa cruz de novo. Nada muda até esse último toque cair no lugar certo. Aperte o botão giratório para sair sem salvar. Se o toque estiver muito deslocado, também dá para chegar a TOQUE, CALIBRAR com o botão giratório.

![Calibração do toque](images/manual/touch-calibration.png)

### O painel da direita

| Item | O que é |
|---|---|
| **HARDWARE** | O analisador para o qual este firmware é feito: DeepVNA 101, HW 3.2. Não é lido do seu aparelho, então não prova qual placa você tem. |
| **ID DO APARELHO** | 24 letras e números que pertencem ao processador interno. Não há dois iguais. |

ID DO APARELHO serve para distinguir um analisador de outro quando você pede ajuda. **Não** é o número de série da caixa nem da etiqueta. O da imagem é inventado.

### As duas linhas de baixo

**FIRMWARE** é a versão em uso.

**VERIFICAÇÃO**, na última linha, é um autoteste que se atualiza cerca de uma vez por segundo. Você deve ver:

| Item | Correto |
|---|---|
| CODEC | Um número em torno de 1000/S ou mais, e não NO DATA |
| REF, SIG | Os dois bem acima de zero |
| SI5351, AIC | OK |
| ADC | Dois números diferentes de zero |
| LCD | NT35510 ou RM68120. Os dois são normais. É o painel com que o seu aparelho foi fabricado. |

Se algo estiver errado, anote a linha inteira e inclua-a quando relatar o problema.

## 12. Todas as mensagens e o que fazer

| Mensagem | Significado | Faça isto |
|---|---|---|
| VARRENDO | Espera a primeira varredura | Aguarde. Se não sumir, procure a etiqueta PAUSA. |
| VARREDURA EM PAUSA / VARREDURA EM CURSO | Você deu um aperto duplo | Outro aperto duplo muda de novo |
| SEM CAL | Nenhuma calibração salva cobre esta varredura | Calibre uma faixa que a contenha |
| NÃO COBRE SUA ÚLTIMA VARREDURA / NÃO É SUA ÚLTIMA VARREDURA | A faixa escolhida para calibrar não contém o que você mediu por último | Escolha uma que contenha, ou siga em frente se vai medir outra coisa (seção 5) |
| SEM CARGA | A porta 1 vê um aberto | Confira as conexões |
| CURTO | A porta 1 vê um curto | Procure um fio solto nos conectores |
| RESPOSTA PLANA | ROE baixa em toda parte | Normal com uma carga fantasma |
| VERIFICAR, Sem mínimo útil | Aberto, curto, plana, uma ROE mínima acima de 10 ou uma leitura impossível: não há o que aconselhar | Confira o cabo, o ponto de alimentação e a banda |
| CORTAR, AUMENTAR, RECOLHER ou ESTENDER e um comprimento | A mudança que leva o mínimo ao seu alvo | Veja "Ajustar a antena" na seção 6 |
| SEM PASSANTE | TESTE DE FILTRO: esta faixa foi calibrada sem passante, então a perda não é exata | Calibre a faixa com ADICIONAR PASSANTE em SIM (seção 5) |
| SEM SINAL | TESTE DE FILTRO: nada passa da porta 1 para a porta 2 | Conecte o filtro, ou amplie a varredura até a parte que ele deixa passar |
| SEM CORTE | TESTE DE FILTRO: toda a varredura passa mais ou menos igual | Amplie INÍCIO MHZ e FIM MHZ. Normal com só um cabo entre as portas. |
| CAL RUIM, Leitura impossível | Uma leitura que nenhuma antena pode dar | Refaça a calibração (seção 5) |
| PADRÃO ERRADO, ESPERADO ... | A peça na porta não parece a certa | Troque ou aperte a peça e depois aperte MEDIDA |
| VERIFIQUE A CARGA, NÃO É 50 OHMS EM TUDO | A carga está ruim em uma parte da faixa | Aperte-a ou tente outra (seção 5) |
| CALIBRAÇÃO CANCELADA | Você saiu antes do fim | Nada foi salvo. Comece de novo. |
| CALIBRAÇÃO SALVA | Pronto | Confirme com a carga (seção 5) |
| ANTIGA, REFAZER | ESTA VARREDURA foi salva para uma faixa que não cobre mais a de ANALISADOR | Normal depois de mudar INÍCIO MHZ ou FIM MHZ, ou de desligar. A antiga ainda vale para varreduras que caibam nela. |
| FAIXA e dois números | O valor digitado está fora dos limites | Digite um que esteja dentro |
| CONECTE O DISPOSITIVO DA PORTA 1 À 2 | Você escolheu S21 | Conecte-o e defina INÍCIO MHZ e FIM MHZ |
| SÓ PORTA 1 | Você voltou para S11 | Nada |
| ACIMA DE 810 MHZ: 5º HARMÔNICO, MENOS SINAL | Um lembrete | Espere uma curva mais irregular |
| SALVO e um nome | O arquivo está no analisador | Nada |
| NÃO FOI POSSÍVEL SALVAR | O arquivo não foi gravado | Veja a seção 13 |
| COPIE STATIO.LNG PARA O DISCO DO APARELHO | Falta o arquivo de idiomas | Copie-o como na seção 2 |
| PADRÕES RESTAURADOS | Você apertou PADRÕES | Nada |

## 13. Solução de problemas

| Problema | Tente isto, em ordem |
|---|---|
| A leitura não muda | Procure a etiqueta PAUSA. Aperto duplo. Se um teclado ou uma lista estiver aberto, feche. |
| Tocar em uma faixa em CALIBRAR não a inicia | Toque de novo. O primeiro toque só a destaca. |
| A ROE parece errada | Procure SEM CAL. Depois coloque a carga: ela deve ler perto de 1.00. Se não, calibre de novo. |
| A ROE muda quando você toca ou mexe no cabo | Aperte os conectores. Se ainda mudar, a parte externa do coaxial faz parte da antena. Acrescente um choke no ponto de alimentação e meça de novo. |
| O mínimo está muito longe da banda | Tente VARRER BANDAS, ou uma varredura larga em ANALISADOR, para achar onde a antena realmente está |
| A ROE é boa, mas a antena não recebe nada | A perda de uma linha longa ou molhada faz qualquer ROE parecer melhor. Meça a perda em TESTE DE CABO, ou meça no ponto de alimentação. |
| A leitura fica pulando | Um transmissor forte por perto pode entrar na porta 1. Mude de lugar ou espere ele parar. |
| A calibração recusa uma peça | Aperte a peça. Confira se tirou a anterior. Use REFAZER para medir o aberto de novo. |
| NÃO FOI POSSÍVEL SALVAR | O disco pode estar cheio. Copie os arquivos, apague-os e salve de novo. |
| O idioma não muda | Copie `STATIO.LNG` de novo, ejete o disco e reinicie |
| O toque cai no lugar errado | Ajustes, TOQUE, CALIBRAR (seção 11). Até lá, use o botão giratório. Ele faz tudo. |
| O botão gira ao contrário | AJUSTES, SENTIDO DO BOTÃO |
| A bateria mostra dois traços | Não há leitura. O analisador funciona assim mesmo. Reinicie. |
| O analisador não liga depois de uma atualização | Copie o arquivo de novo como na seção 2, ou volte ao firmware de fábrica |

Ainda não funciona? Abra um [issue](https://github.com/STATIO-OS/STATIO-VNA/issues). Inclua a versão, a linha VERIFICAÇÃO, o que você conectou, o que fez e o que viu. Uma foto da tela é o que mais ajuda.

## 14. Limites conhecidos da 1.5.0

| Limite | O que fazer |
|---|---|
| As faixas padrão não cobrem TESTE DE CABO, exceto com trechos muito longos | Calibre ESTA VARREDURA (seção 7) |
| A etiqueta no fim de uma varredura VHF/UHF ou SERVIÇOS diz SEM CAL | Abra a banda em ANTENA e leia a etiqueta lá |
| SÓ ESTA BANDA guarda uma banda por vez | Use HF COMPLETO ou outra faixa completa para cobrir várias |
| REGISTRO mostra nove nomes e nenhum detalhe | Leia os arquivos em um computador |
| FAIXA LIVRE e ESTA VARREDURA usam o mesmo lugar na memória | Fica a última que você fez |
| 101 ou 201 pontos na tela | Estreite a varredura para ver detalhes, ou leia até 1001 pontos pela USB (seção 15) |
| Acima de 810 MHz há menos sinal, e as leituras ainda estão sendo comparadas com o firmware de fábrica | Use-as como orientação |
| Calibrações e arquivos salvos não têm data | Tome nota |

## 15. Referência

### A ROE em números simples

| ROE | Perda de retorno | Potência refletida | Na prática |
|---|---|---|---|
| 1.0 | Mais de 40 dB | 0% | Casamento perfeito. Só uma carga dá isso. |
| 1.2 | 20.8 dB | 0.8% | Excelente |
| 1.5 | 14.0 dB | 4% | Boa. Não há motivo para continuar ajustando. |
| 2.0 | 9.5 dB | 11% | Utilizável. Alguns rádios começam a reduzir a potência por aqui. |
| 3.0 | 6.0 dB | 25% | Use um acoplador ou conserte a antena |
| 5.0 | 3.5 dB | 44% | Conserte a antena |
| 10 | 1.7 dB | 67% | Há algo errado |

**Perda de retorno: um número maior é um casamento melhor.** Ela diz quanto a reflexão fica abaixo do sinal enviado. Com 20 dB volta muito pouco. Com 2 dB volta a maior parte.

### Bandas

| Grupo | Bandas |
|---|---|
| HF | 160M 1.8 a 2.0, 80M 3.5 a 4.0, 60M 5.3305 a 5.4065, 40M 7.0 a 7.3, 30M 10.1 a 10.15, 20M 14.0 a 14.35, 17M 18.068 a 18.168, 15M 21.0 a 21.45, 12M 24.89 a 24.99, 10M 28.0 a 29.7, 6M 50 a 54 |
| VHF/UHF | 2M 144 a 148, 1.25M 222 a 225, 70CM 420 a 450, 33CM 902 a 928, 23CM 1240 a 1300 |
| SERVIÇOS | CB 26.965 a 27.405, AIR 118 a 137, MURS 151.82 a 154.6, MARINE 156 a 162.025, GMRS 462.55 a 467.725 |
| LORA | 433.05 a 434.79, 863 a 870, 902 a 928 |

*Em MHz. São faixas de medida, não permissão para transmitir. Consulte as normas do seu país.*

### Tipos de cabo

> **Só como referência.** São valores típicos. O valor real é o dado pelo fabricante do cabo para o código exato impresso na capa. Cabos vendidos com o mesmo nome podem variar, principalmente o RG-8X.

| Tipo | Fator de velocidade |
|---|---|
| RG-58, RG-213 | 0.66 |
| RG-316 | 0.695 |
| RG-8X | 0.78 |
| LMR-240 | 0.84 |
| LMR-400 | 0.85 |
| 1/2 Heliax | 0.88 |

O analisador usa estes mesmos valores no ajuste CABO. Se o valor do fabricante for diferente, a distância correta é a leitura x o valor do fabricante / o valor desta tabela.

### Limites

| | |
|---|---|
| Frequência | 50 kHz a 1350 MHz |
| Pontos | 101 ou 201 na tela, até **1001** com o comando USB `scan` |
| Trecho em TESTE DE CABO | 5 a 200 m |
| Comprimento do elemento | 1 cm a 200 m |
| Calibrações salvas | Seis: quatro faixas, esta banda, e esta varredura ou uma faixa livre |

### Console USB

Com o analisador ligado normalmente e o USB conectado, ele responde como uma porta serial. Os comandos mais úteis:

| Comando | Resposta |
|---|---|
| `version` | A versão do firmware |
| `info` | O aparelho e sua faixa |
| `vbat` | A bateria em milivolts |
| `scan {start Hz} {stop Hz} [points] [outmask]` | Uma varredura. Some os números de outmask: 1 frequência, 2 S11, 4 S21. Para os três, use 7. Sem outmask ele varre, mas não envia leituras. |

Por exemplo, `scan 14000000 14350000 101 3` envia 101 linhas de frequência e S11 para 20 metros.

Para o maior detalhe, peça 1001: `scan 14000000 14350000 1001 3`. Qualquer número de 1 a 1001 serve, seja qual for o ajuste PONTOS. O analisador varre 101 pontos por vez, então 1001 pontos levam cerca de dez vezes o tempo de 101.

### Palavras

| Palavra | Significado |
|---|---|
| S11 | A parte do sinal que volta a sair pela porta 1 |
| S21 | A parte que passa da porta 1 para a porta 2 |
| ROE (SWR) | Quão bom é o casamento. 1 é perfeito. |
| Perda de retorno (RL) | A mesma coisa em dB. Quanto maior, melhor. |
| R, X | Resistência e reatância. Juntas formam a impedância. +j é indutiva, -j é capacitiva. |
| Mínimo | A frequência com a ROE mais baixa |
| Padrão | Um aberto, curto ou carga usado para calibrar |
| Passante | Uma ligação direta da porta 1 à porta 2 |
| Fator de velocidade | A rapidez de um sinal no cabo, comparada com a da luz |
| Harmônico | Um múltiplo do sinal que o analisador gera. Ele o usa para chegar a frequências mais altas. |

<div class="card">

## 16. Cartão rápido

**Botão giratório:** girar para mover · apertar para escolher · segurar 1 s, voltar · segurar 2.5 s, tela inicial · aperto duplo, congelar

**Sempre**

1. Rádio desconectado da linha. Descarregue a estática.
2. Calibre na ponta do cabo: aberto, curto, carga.
3. Confirme: a carga lê perto de 1.00.
4. Conecte e meça. Procure CAL no alto, e nenhuma etiqueta PAUSA.

| Trabalho | Abra | Se está bom |
|---|---|---|
| Esta antena é boa? | ANTENA, escolha BANDA | Etiqueta verde, mínimo perto do alvo |
| Em quais bandas ela é boa? | VARRER BANDAS | Barras longas, porcentagem alta |
| Onde o cabo está ruim? | CABO, vista FALHAS, ponta distante aberta | Um pico, no comprimento do cabo |
| Quanto ele perde? | CABO, vista PERDA, ponta distante aberta | Uma curva suave perto do valor do fabricante |
| O filtro funciona? | TESTE DE FILTRO | Perto de 0 dB onde deve deixar passar |

| Se você vê | Pense em |
|---|---|
| SEM CAL | Calibrar |
| SEM CARGA | Desconectado, ou rompido |
| CURTO | Um fio solto ou água |
| RESPOSTA PLANA | Carga fantasma, ou uma linha com muita perda |
| PAUSA | Congelado. Aperto duplo. |

</div>

---

O STATIO VNA é software livre sob a licença GPL-3.0, baseado no NanoVNA-F de BH5HNU, com agradecimento a Leon Huang, da DeepElec. Anthony "K4DIA" Pelfanio.
