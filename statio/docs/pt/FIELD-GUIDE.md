# Guia de campo do DeepVNA 101

O que você deve ver, quando deve ver e o que significa quando não vê.

Este guia é para quem tem um DeepVNA 101, com o **firmware de fábrica** ou com o **STATIO VNA**. As medidas são as mesmas. Só mudam os botões, então cada trabalho mostra os dois.

**Sobre os passos de fábrica.** Os nomes dos menus vêm do manual da DeepElec e do código publicado do NanoVNA-F, do qual nasceu o DeepVNA 101. Aqui eles aparecem em inglês. As versões de fábrica variam, então a sua pode usar outro nome ou ter o item em outro menu. Se algo não combinar com a sua tela, siga o manual da DeepElec para o botão e este guia para o resultado.

O STATIO VNA tem o seu próprio [Manual do usuário](USER-MANUAL.md) completo.

*Tradução do guia em inglês. Se houver diferença, vale a versão em inglês. Se encontrar um erro, avise em [Issues](https://github.com/STATIO-OS/STATIO-VNA/issues).*

## Conteúdo

1. [Qual firmware eu tenho?](#1-qual-firmware-eu-tenho)
2. [As quatro imagens que você deve conhecer](#2-as-quatro-imagens-que-você-deve-conhecer)
3. [Orientar-se no firmware de fábrica](#3-orientar-se-no-firmware-de-fábrica)
4. [Antes de cada medida](#4-antes-de-cada-medida)
5. [Calibre e confirme](#5-calibre-e-confirme)
6. [Trabalho: conferir uma antena](#6-trabalho-conferir-uma-antena)
7. [Trabalho: ajustar uma antena](#7-trabalho-ajustar-uma-antena)
8. [Trabalho: testar um cabo coaxial](#8-trabalho-testar-um-cabo-coaxial)
9. [Trabalho: testar uma carga fantasma](#9-trabalho-testar-uma-carga-fantasma)
10. [Trabalho: testar um filtro](#10-trabalho-testar-um-filtro)
11. [Quando algo parece errado](#11-quando-algo-parece-errado)
12. [Registro da antena](#12-registro-da-antena)
13. [Cartão de bolso](#13-cartão-de-bolso)

---

## 1. Qual firmware eu tenho?

Ligue e olhe a primeira tela depois da partida.

| Você vê | Você tem |
|---|---|
| Logo de início, um gráfico com várias curvas | Firmware de fábrica |
| Seis quadros grandes: ANTENA, CABO, VARRER BANDAS, ANALISADOR, CALIBRAR, TESTE DE FILTRO | STATIO VNA |

Os dois se instalam do mesmo jeito e você pode trocar de um para o outro. Para seguir este guia, qualquer um serve.

## 2. As quatro imagens que você deve conhecer

Aprenda estas quatro e você saberá de relance se uma leitura faz sentido. Valem para qualquer analisador.

![As quatro imagens que você deve conhecer](images/manual/known-pictures.png)

| Na porta 1 | ROE | Perda de retorno (LOGMAG) | Carta de Smith |
|---|---|---|---|
| **Nada, ou um aberto** | Sai por cima | Plana em 0 dB | Um ponto na extrema **direita** |
| **Um curto** | Sai por cima | Plana em 0 dB | Um ponto na extrema **esquerda** |
| **Uma carga de 50 ohms** | Plana, muito perto de 1 | Plana, bem embaixo, muitas vezes -35 dB ou menos | Um ponto no **centro** |
| **Uma antena** | Um vale | Um entalhe | Uma curva que passa perto do centro |

Daqui saem duas coisas:

- **Um aberto e um curto parecem iguais em um gráfico de ROE.** Só a carta de Smith, ou as palavras na tela do STATIO, os distinguem.
- **Com um trecho de cabo no meio, os pontos do aberto e do curto se esticam em um arco** pela borda externa. É o cabo, e é normal.

## 3. Orientar-se no firmware de fábrica

### Abrir o menu

Aperte o botão giratório, ou toque no lado direito do gráfico. Gire para andar pelo menu e aperte para escolher, ou toque no item. BACK sobe um nível.

### Onde fica cada coisa

| Para isto | Procure em | Itens |
|---|---|---|
| Definir as frequências | STIMULUS | START, STOP, CENTER, SPAN |
| Congelar a varredura | STIMULUS | PAUSE SWEEP |
| Escolher o que uma curva mostra | DISPLAY, FORMAT | LOGMAG, PHASE, DELAY, SMITH, SWR e outros |
| Escolher S11 ou S21 para uma curva | DISPLAY, CHANNEL | S11 REFLECT, S21 THROUGH |
| Mostrar ou ocultar curvas | DISPLAY, TRACE | TRACE 0 a TRACE 3 |
| Mudar a escala vertical | DISPLAY, SCALE | SCALE/DIV, REFERENCE POSITION |
| Mostrar ou ocultar marcadores | MARKER | SELECT MARKER, 1 a 4 |
| Ampliar em torno de um marcador | MARKER | START, STOP, CENTER, SPAN, cada um com uma seta |
| Calibrar | CAL | CALIBRATE, RESET, CORRECTION |
| Salvar e carregar uma calibração | RECALL/SAVE, ou dentro de CAL | SAVE 0 a 4, RECALL 0 a 4 |
| Corrigir a tela de toque, mudar o idioma | DISPLAY ou CONFIG | TOUCH CAL, LANGSET |

FORMAT, SCALE e CHANNEL mudam só a **curva ativa**. No manual da DeepElec, a curva ativa é a que tem o nome sobre fundo colorido. Se mudar a linha errada, escolha primeiro a curva.

### As letras na borda esquerda

Estas letrinhas são o único sinal de que há uma calibração em uso.

| Letras | Significado |
|---|---|
| **C0** a **C4** | A calibração dessa posição está em uso, na faixa para a qual foi feita |
| **c0** a **c4**, com c minúsculo | A posição está em uso, mas a faixa mudou. Os valores entre os pontos são estimados. |
| **C\*** | Há uma calibração em uso, mas modificada ou não salva |
| **D R S T X** | As correções aplicadas. D, R e S vêm do aberto, do curto e da carga. T vem do passante e X da isolação. |
| **Nada** | Não há calibração. Não confie nos números. |

O STATIO VNA diz isso com palavras no alto: CAL e o nome da faixa, ou SEM CAL.

### Uma tela limpa para antenas

A tela inicial de fábrica mostra mais do que você precisa para uma antena. Para simplificar:

1. DISPLAY, TRACE: desligue todas as curvas menos uma.
2. DISPLAY, CHANNEL: S11 REFLECT.
3. DISPLAY, FORMAT: SWR.

**Você deve ver** uma só linha. Sem nada conectado, ela fica no alto da tela.

## 4. Antes de cada medida

| Confira | Por quê |
|---|---|
| O rádio está desconectado da linha | Transmitir para dentro do analisador o destrói |
| Você encostou por um momento o central da linha na malha | A estática pode danificar a porta 1 |
| Não há tempestade por perto | Nesse caso nunca conecte uma antena externa |
| Os conectores estão apertados com os dedos. Gire a porca, não a peça. | Conectores frouxos são a causa mais comum de leituras estranhas |
| A bateria tem carga | |
| Você sabe de qual faixa de frequências precisa | A calibração é feita para essa faixa |

## 5. Calibre e confirme

**Primeiro defina a faixa de frequências, depois calibre.** Calibre no ponto onde a antena ou o cabo será conectado: na ponta do seu cabo curto, se usar um.

| Passo | Firmware de fábrica | STATIO VNA | O que você deve ver |
|---|---|---|---|
| Escolher a faixa | STIMULUS, START e STOP | CALIBRAR, escolha uma faixa | |
| Apagar a antiga | CAL, RESET | Não precisa | Fábrica: as letras da esquerda somem |
| Começar | CAL, CALIBRATE | Aperte na faixa, ou toque nela duas vezes | O STATIO avisa se a faixa não cobre a sua última varredura |
| Aberto na porta 1 | Espere 3 segundos. OPEN. | Aperte | Fábrica: o destaque passa para o próximo item. STATIO: pede a próxima peça. |
| Curto na porta 1 | Espere 3 segundos. SHORT. | Aperte | O mesmo |
| Carga na porta 1 | Espere 3 segundos. LOAD. | Aperte | O mesmo. O STATIO termina aqui com um sinal verde. |
| Isolação, só para S21 | Carga na porta 1 e na porta 2, ou porta 2 vazia. ISOLN. | ADICIONAR ISOL. em SIM antes de começar | |
| Passante, só para S21 | Cabo da porta 1 à porta 2. THRU. | ADICIONAR PASSANTE em SIM antes de começar | |
| Salvar | DONE, depois SAVE 0 a 4 | Automático | Fábrica: aparecem letras à esquerda, como C0 D R S |

O firmware de fábrica aceita o que estiver na porta, mesmo a peça errada, e não avisa. O STATIO VNA confere o curto e a carga. **Nenhum dos dois consegue conferir o aberto por você.**

### Confirme sempre

| Faça isto | Você deve ver | Se não |
|---|---|---|
| Deixe a carga no lugar | ROE muito perto de 1.00. O ponto de Smith está no centro. | Calibre de novo |
| Tire a carga | A ROE sai por cima. O ponto pula para a direita. | Calibre de novo |
| Coloque o curto | A ROE sai por cima. O ponto pula para a esquerda. | Calibre de novo |

Se os três estiverem certos, acredite no analisador. Se algum estiver errado, não meça nada ainda.

## 6. Trabalho: conferir uma antena

| Passo | Firmware de fábrica | STATIO VNA |
|---|---|---|
| 1 | Coloque START e STOP um pouco mais largos que a banda. Para 20 metros, de 13.8 a 14.6 MHz. | ANTENA, depois BANDA |
| 2 | Procure as letras C à esquerda | Procure CAL no alto |
| 3 | Conecte a antena à porta 1 | O mesmo |
| 4 | Ligue um marcador. Gire o botão para levá-lo ao ponto mais baixo. | O mínimo já vem marcado |
| 5 | Leia a ROE e a frequência no marcador | Leia o número grande e a etiqueta colorida |

![Trabalho: conferir uma antena](images/manual/callout-antenna.png)

*STATIO VNA. No firmware de fábrica você vê o mesmo vale, sem o sombreado da banda nem o veredito.*

### O que a forma diz

| Você vê | Significa |
|---|---|
| Um vale dentro da banda, com o fundo abaixo de 1.5 | Uma boa antena, sintonizada onde você quer |
| Um vale, mas em frequência baixa demais | A antena é comprida demais |
| Um vale, mas em frequência alta demais | A antena é curta demais |
| Um vale no lugar certo, com o fundo acima de 2 | Comprimento certo, impedância errada. Confira o ponto de alimentação, o balun, os radiais e a altura. |
| Um vale muito estreito | Normal em uma antena curta ou carregada, como uma móvel |
| Vários vales | Normal em uma antena multibanda |
| Nenhum vale, ROE alta em toda parte | Nada conectado, um rompimento, um curto ou a banda errada |
| Nenhum vale, ROE baixa em toda parte | Uma carga fantasma, ou uma linha com tanta perda que esconde a antena |
| Ondulações regulares na curva | Uma linha longa com descasamento no fim, ou um conector ruim na linha |

### Essa ROE é boa?

| ROE | Perda de retorno | Potência refletida | O que fazer |
|---|---|---|---|
| 1.5 ou menos | 14 dB ou mais | 4% ou menos | Pare. Está pronto. |
| 2.0 | 9.5 dB | 11% | Serve para a maioria dos rádios |
| 3.0 | 6.0 dB | 25% | Use um acoplador, ou trabalhe na antena |
| Acima de 5 | Menos de 3.5 dB | Mais de 44% | Ache primeiro a falha |

**Perda de retorno: um número maior é um casamento melhor.** Ela diz quanto a reflexão fica abaixo do sinal enviado.

**A linha pode enganar.** A perda do coaxial faz a ROE do lado do rádio parecer melhor que a da antena. Se uma antena parece boa mas não funciona, teste o cabo (seção 8) ou meça no ponto de alimentação.

## 7. Trabalho: ajustar uma antena

1. Meça a antena como na seção 6. Anote o mínimo.
2. Calcule a mudança, para um fio ou vareta simples:

   **comprimento novo = comprimento antigo x frequência do mínimo / frequência desejada**

3. Faça mais ou menos metade dessa mudança. Coloque a antena de volta onde estava, afaste-se e meça de novo.
4. Repita até o mínimo ficar onde você quer.

**Exemplo.** Cada lado de um dipolo tem 5.00 m. O mínimo está em 14.000 MHz e você o quer em 14.250. O comprimento novo é 5.00 x 14.000 / 14.250 = 4.91 m, então cada lado está uns 9 cm comprido demais. Corte primeiro 4 ou 5 cm de cada lado e meça.

No STATIO VNA, a vista AJUSTE de ANTENA faz essa conta por você.

| Você deve ver | Se não |
|---|---|
| O mínimo **sobe** quando você encurta | Você mediu antes de colocar a antena no lugar, ou essa parte não controla esta banda |
| O mínimo **desce** quando você alonga | O mesmo |
| O mínimo se move mais ou menos o calculado | Bobinas de carga e metal próximo alteram a conta. Vá em passos menores. |

Dobre o fio sobre ele mesmo antes de cortar. Sempre dá para desdobrar.

## 8. Trabalho: testar um cabo coaxial

### Teste rápido

Calibre e conecte a ponta próxima do cabo à porta 1. Depois faça isto, um de cada vez, na ponta distante.

| Na ponta distante | Você deve ver | Se não |
|---|---|---|
| Uma carga de 50 ohms | ROE perto de 1 em toda a faixa | Um conector ruim, um cabo danificado ou um cabo que não é de 50 ohms |
| Nada | ROE alta. Na carta de Smith, um arco ou círculos perto da borda externa. | Se a curva entra em espiral para o centro, o cabo tem muita perda |
| Mexa em cada conector | A curva não se move | Um conector ruim. Refaça-o. |

### Achar o comprimento, ou um rompimento, com qualquer firmware

Funciona porque um cabo aberto parece um curto em uma frequência exata.

1. Calibre na porta 1. Comece na frequência mais baixa do analisador, ou em 1 MHz.
2. Conecte o cabo com a ponta distante **aberta**.
3. Coloque FORMAT em SMITH. No STATIO VNA fica em ANALISADOR, FORMATO.
4. A partir da frequência mais baixa, ache o **primeiro** ponto em que a curva chega à extrema **esquerda** da carta. Ali a resistência e a reatância estão as duas perto de zero.
5. Leia essa frequência com um marcador.

**Comprimento em metros = 75 x fator de velocidade / frequência em MHz**

**Comprimento em pés = 246 x fator de velocidade / frequência em MHz**

**Exemplo.** Um cabo RG-58, fator de velocidade 0.66, chega pela primeira vez ao lado esquerdo em 2.70 MHz. 75 x 0.66 / 2.70 = 18.3 metros. Se você sabe que o cabo tem 30 metros, ele está rompido por volta dos 18.

> **Só como referência.** São valores típicos. O valor real é o dado pelo fabricante do cabo para o código exato impresso na capa. Cabos vendidos com o mesmo nome podem variar, principalmente o RG-8X.

| Cable | Fator de velocidade |
|---|---|
| RG-58, RG-213, dielétrico sólido | 0.66 |
| RG-316 | 0.695 |
| RG-8X | 0.78 |
| LMR-240 | 0.84 |
| LMR-400 | 0.85 |
| 1/2 Heliax | 0.88 |

### Achar a falha com o STATIO VNA

CABO mostra a distância na parte de baixo e desenha um pico em cada falha.

![Achar a falha com o STATIO VNA](images/manual/callout-cable.png)

*A marca 6 é uma emenda ruim a 7.4 metros. A marca 7 é a ponta distante aberta. Um cabo bom mostra só a ponta distante.*

### Medir a perda

1. Deixe a ponta distante aberta, ou em curto.
2. **Fábrica:** FORMAT, LOGMAG em S11. Leia os dB na sua frequência e **divida por dois**. O sinal desceu pelo cabo e voltou, então perdeu duas vezes.
3. **STATIO VNA:** CABO, VISTA, PERDA. Já está dividido.

**Exemplo.** S11 lê -2.2 dB em 14 MHz. A perda é de 1.1 dB.

Perda típica de um cabo em bom estado, 30 metros (100 pés) em 14 MHz:

| Cable | Cerca de |
|---|---|
| RG-316 | 3 dB |
| RG-58 | 1.7 dB |
| RG-8X | 1.2 dB |
| LMR-240 | 0.9 dB |
| RG-213 | 0.8 dB |
| LMR-400 | 0.5 dB |

*Números aproximados para orientação. Use a folha de dados do fabricante para aprovar ou reprovar um cabo. A perda é maior em frequências mais altas.*

Se você lê muito mais que isso, o cabo está molhado, velho ou não é o que a etiqueta diz.

## 9. Trabalho: testar uma carga fantasma

1. Calibre na faixa em que vai usá-la.
2. Conecte a carga fantasma à porta 1.

| Você deve ver | Se não |
|---|---|
| Uma linha plana, ROE abaixo de 1.2 em HF | Um vale ou uma inclinação significa que a carga não é boa nessa frequência |
| Muitas vezes sobe devagar em VHF e UHF | Normal. Use a carga só onde ela se mantém baixa. |
| O STATIO diz RESPOSTA PLANA quando a ROE está perto de 1 | Certo para uma carga fantasma |

Deixe a carga fantasma esfriar antes de conectá-la.

## 10. Trabalho: testar um filtro

1. Defina uma faixa que cubra o filtro, com espaço dos dois lados.
2. Calibre com o passo passante.
3. Ligue os dois cabos um ao outro.
4. Coloque o filtro entre eles.

| Passo | Firmware de fábrica | STATIO VNA |
|---|---|---|
| Ver S21 | CHANNEL, S21 THROUGH. FORMAT, LOGMAG. | TESTE DE FILTRO no Início, depois INÍCIO MHZ e FIM MHZ. Dá o tipo do filtro e as bordas. Ou ANALISADOR, MEDIDA. |

| Quando | Você deve ver |
|---|---|
| Cabos ligados um ao outro | Uma linha plana em 0 dB |
| Filtro no lugar | Perto de 0 dB onde deve deixar passar, e bem embaixo onde deve bloquear |

![Trabalho: testar um filtro](images/manual/na-s21.png)

*Um filtro passa-faixa de 2 metros no STATIO VNA. O alto é plano e perto de 0 dB, e os lados caem.*

A leitura mais funda que você obtém sem nada entre as portas é o mais baixo que o analisador consegue ver. Um filtro que bloqueie mais que isso não vai mostrar.

**Nunca conecte um transmissor nem a saída de um amplificador direto à porta 2.**

## 11. Quando algo parece errado

Comece de cima. Pare no primeiro que resolver.

1. **Está congelado?** Fábrica: confira PAUSE SWEEP. STATIO: procure PAUSA.
2. **Está calibrado para esta faixa?** Fábrica: um C maiúsculo e um número à esquerda. STATIO: CAL no alto.
3. **A carga lê perto de 1?** Coloque-a e olhe. Se não, calibre de novo.
4. **Todos os conectores estão apertados?** Olhe a curva enquanto mexe em cada um.
5. **A faixa é a certa?** O mínimo pode estar fora da tela. Faça uma varredura mais larga.
6. **É o cabo?** Conecte a antena com outro.
7. **Há um transmissor por perto?** Emissoras de radiodifusão e outros rádios entram em uma antena grande e fazem a curva pular.

| Você vê | Causa mais provável |
|---|---|
| A curva se move quando você toca no coaxial | Corrente por fora do coaxial. Acrescente um choke no ponto de alimentação. |
| A curva tem picos ou pula | Um sinal forte por perto, ou um conector frouxo |
| A curva fica irregular em UHF | Normal. Quanto mais alto, menos sinal o analisador tem. |
| Os dois firmwares diferem um pouco entre 810 e 900 MHz | Esperado. Eles passam para um sinal mais fraco em pontos diferentes. |
| Perda de retorno acima de 0 dB, ou uma ROE sem sentido | A calibração está errada ou é de outra faixa |
| Na tela de fábrica muda a linha errada | Outra curva está ativa |

## 12. Registro da antena

Anote as leituras quando a antena é nova e funciona. Na próxima vez que ela falhar, você saberá o que mudou. Imprima esta página.

| | |
|---|---|
| Estação ou local | |
| Antena | |
| Altura e direção | |
| Tipo e comprimento da linha | |
| Data e tempo | |
| Medido em (lado do rádio ou ponto de alimentação) | |

| Banda | Mínimo, MHz | ROE no mínimo | ROE, borda baixa | ROE, borda alta | Arquivo |
|---|---|---|---|---|---|
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |

| Linha | Leitura |
|---|---|
| Comprimento medido | |
| Perda, e em qual frequência | |
| Falhas, e a que distância | |

<div class="card">

## 13. Cartão de bolso

**1. Segurança.** Rádio desconectado. Sem estática. Sem tempestades.

**2. Calibre.** Defina a faixa. Aberto, curto, carga, na ponta do cabo curto.

**3. Confirme.**

| Na porta | ROE | Ponto de Smith |
|---|---|---|
| Carga | Perto de 1 | Centro |
| Aberto | Sai por cima | Direita |
| Curto | Sai por cima | Esquerda |

**4. Meça.**

| Você vê | Significa |
|---|---|
| Mínimo em frequência baixa demais | Comprida demais |
| Mínimo em frequência alta demais | Curta demais |
| No lugar certo, pouco fundo | Ponto de alimentação, balun ou radiais |
| Alta em toda parte | Rompimento, curto ou banda errada |
| Baixa em toda parte | Carga fantasma ou linha com perda |

**5. Números.** ROE 1.5 é boa. 2.0 é utilizável. 3.0 precisa de um acoplador.

**Cabo, ponta distante aberta:** comprimento em metros = 75 x fator de velocidade / primeiros MHz no lado esquerdo da carta de Smith. Perda = metade de S11 em dB.

**Está calibrado?** Fábrica: C e um número à esquerda. STATIO: CAL no alto.

</div>

---

Escrito para donos do DeepVNA 101 por Anthony "K4DIA" Pelfanio. O DeepVNA 101 é fabricado pela DeepElec. Este não é um documento da DeepElec.
