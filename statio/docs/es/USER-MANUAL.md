# Manual de usuario de STATIO VNA

Para STATIO VNA 1.5.0 en el DeepVNA 101 (hardware 3.2).

> **¿Cuántos puntos?** La pantalla muestra 101 puntos en cada barrido, o 201 si lo elige en Ajustes. Por USB, una computadora puede pedir **hasta 1001 puntos** en un barrido con el comando `scan`. Vea la sección 15.

Este manual le dice qué hacer, qué debe ver al hacerlo y qué significa si ve otra cosa. Recorra las secciones 1 a 5 una vez. Después, vaya directamente a la tarea que necesite.

Si es nuevo con los analizadores, o si usa el firmware de fábrica, lea también la [Guía de campo del DeepVNA 101](FIELD-GUIDE.md). Cubre las mismas tareas con los dos firmwares.

Las pantallas de este manual las dibuja el propio código de interfaz del firmware, en el simulador de escritorio y con antenas y cables de ejemplo. La disposición es igual a la de su analizador. Sus números serán distintos. Los puntos azules numerados se añadieron para este manual. Los decimales se escriben con punto, como en la pantalla.

*Traducción del manual en inglés. Si hay diferencias, vale la versión en inglés. Si encuentra un error, avise en [Issues](https://github.com/STATIO-OS/STATIO-VNA/issues).*

## Contenido

1. [Conozca el analizador](#1-conozca-el-analizador)
2. [Instalar, comprobar y volver atrás](#2-instalar-comprobar-y-volver-atrás)
3. [Primer encendido](#3-primer-encendido)
4. [Cómo moverse](#4-cómo-moverse)
5. [Calibrar](#5-calibrar)
6. [Comprobar una antena (ANTENA)](#6-comprobar-una-antena-antena)
7. [Prueba de cable](#7-prueba-de-cable)
8. [Barrido de bandas](#8-barrido-de-bandas)
9. [Analizador](#9-analizador), [Prueba de filtro](#prueba-de-filtro)
10. [Guardar resultados y sacarlos](#10-guardar-resultados-y-sacarlos)
11. [Ajustes](#11-ajustes)
12. [Todos los mensajes y qué hacer](#12-todos-los-mensajes-y-qué-hacer)
13. [Solución de problemas](#13-solución-de-problemas)
14. [Límites conocidos de la 1.5.0](#14-límites-conocidos-de-la-150)
15. [Referencia](#15-referencia)
16. [Tarjeta rápida](#16-tarjeta-rápida)

---

## 1. Conozca el analizador

![Conozca el analizador](../images/photo-home.jpg)

*Sujételo así: los puertos a la izquierda, la perilla a la derecha.*

| Parte | Para qué sirve |
|---|---|
| PUERTO 1 | Envía la señal de prueba y escucha lo que vuelve. Todos los trabajos de antena y de cable usan solo este puerto. |
| PUERTO 2 | Escucha lo que pasa a través. Solo se usa para S21, en PRUEBA DE FILTRO y en el Analizador: filtros, atenuadores y amplificadores con suficiente atenuación. |
| Perilla | Girar, pulsar, mantener. Hace todo lo que hace la pantalla táctil. |
| Pantalla táctil | Toque un cuadro, una fila o una tecla. Las teclas del teclado numérico responden en cuanto las toca. Todo lo demás responde al levantar el dedo. |
| Interruptor | Encender y apagar. |
| USB-C | Carga, el disco del analizador (sección 2) y la consola USB (sección 15). |

### Proteja los puertos

- **Nunca transmita hacia el analizador.** Desconecte primero la radio de la línea.
- **Aléjese de otros transmisores.** Una antena junto a otra que transmite puede meter en el puerto 1 potencia suficiente para dañarlo.
- **Descargue la estática.** Una un momento el conductor central de la línea con su malla antes de conectarla, sobre todo con un hilo largo o con tiempo seco y ventoso.
- **Nunca conecte una antena exterior con una tormenta cerca.**
- **Gire la tuerca, no la pieza.** Los conectores SMA se desgastan cuando gira el pin central. Basta con apretar a mano.

## 2. Instalar, comprobar y volver atrás

### Antes de empezar

Descargue de deepelec.com el firmware de fábrica para el hardware 3.2 y guárdelo. Es su camino de vuelta. Cargue la batería.

STATIO VNA guarda sus ajustes y calibraciones en su propia parte de la memoria. No escribe sobre los de fábrica.

### Instalar o actualizar

| Paso | Haga esto | Debe ver |
|---|---|---|
| 1 | Descargue `update.bin` y `STATIO.LNG` de [Releases](https://github.com/STATIO-OS/STATIO-VNA/releases). | Dos archivos. `STATIO.LNG` hace falta para usar el analizador en español. |
| 2 | Apague el analizador. Conecte el USB-C a la computadora. | Nada en la pantalla del analizador. |
| 3 | Mantenga pulsada la perilla y encienda. | Un disco nuevo en la computadora. El analizador muestra la pantalla del cargador, no el arranque normal. |
| 4 | Copie `update.bin` y `STATIO.LNG` en la raíz de ese disco. Copie los dos en cada actualización. | La copia termina. |
| 5 | Expulse el disco en la computadora. | El disco desaparece. |
| 6 | Apague y vuelva a encender. | La pantalla oscura un momento, el símbolo de STATIO unos 2.5 segundos y luego Inicio. |
| 7 | Gire hasta SETTINGS y pulse. En la fila LANGUAGE, pulse hasta ver ESPAÑOL. | La línea de abajo dice FIRMWARE, STATIO VNA 1.5.0. |

**Si no aparece ningún disco:** la perilla no estaba pulsada antes de encender, o el cable solo sirve para cargar. Pruebe otra vez con otro cable.

**Si la línea de versión muestra el número anterior:** la copia no terminó antes de apagar. Repítala y espere a que el disco se expulse.

**Si la pantalla sigue oscura más de unos segundos, o muestra ruido:** vuelva al firmware de fábrica. El cargador es un programa aparte y una actualización no lo toca.

### Volver al firmware de fábrica

Haga los mismos pasos con los archivos del paquete de fábrica, según sus propias instrucciones. Sus ajustes y calibraciones de fábrica deberían seguir ahí. Si no están, vuelva a calibrar.

## 3. Primer encendido

Esto es lo que verá, en orden.

| Cuándo | Ve | Qué significa |
|---|---|---|
| Primer momento | La pantalla oscura | Normal. La pantalla se ilumina cuando la imagen de inicio está lista. |
| Unos 2.5 s | El símbolo de STATIO y "DEEPVNA 101 · HW 3.2", todo a la vez | Está arrancando. Pulse la perilla para saltarlo. |
| Después | Inicio, con el cuadro ANTENA resaltado | Listo. |
| Arriba a la derecha | Un punto ámbar y CAL 0 DE 4 RANGOS | Normal en una instalación nueva. Aún no hay nada calibrado. |
| En el extremo derecho | Una batería y un porcentaje | Amarillo por debajo del 20 por ciento. Rojo con la palabra CARGAR por debajo del 10 por ciento. Dos guiones significan que no hay lectura. |

![Primer encendido](images/manual/home-fresh.png)

*Inicio en una instalación nueva. El cuadro CALIBRAR dice "Ningún rango guardado".*

Haga estas tres cosas antes de nada:

1. Gire la perilla un clic. El cuadro resaltado debe avanzar un lugar a la derecha. Si va a la izquierda, abra AJUSTES y cambie SENTIDO DE LA PERILLA.
2. Abra AJUSTES. Elija sus unidades y sus colores.
3. Calibre HF COMPLETA, o el rango que más use (sección 5).

## 4. Cómo moverse

![Cómo moverse](images/manual/callout-home.png)

| Marca | Qué es |
|---|---|
| 1 | **Calibración.** En Inicio y en CALIBRAR cuenta los rangos que ha guardado, de un total de cuatro. En una pantalla de medida nombra la calibración en uso, o dice SIN CAL. |
| 2 | **El cuadro resaltado.** Es lo que se abrirá al pulsar. |
| 3 | Un cuadro sin seleccionar. Tóquelo para abrirlo directamente. |
| 4 | **REANUDAR.** Abre ANTENA en la última banda usada. |
| 5 | **PANTALLA.** Cada pulsación pasa a la siguiente paleta. Desde NOCHE o SOL, la primera pulsación vuelve a la luz normal. |
| 6 | **REGISTRO.** Los nombres de los archivos guardados (sección 10). |
| 7 | **La línea de ayuda.** Siempre dice qué hace la perilla en ese momento. |
| 8 | **ATRÁS, INICIO y PAUSA.** Tóquelos. PAUSA aparece solo en las pantallas de medida. |
| 9 | **AJUSTES.** Siempre es la última tecla (sección 11). |

### La perilla

| Haga esto | Y ocurre esto |
|---|---|
| Girar | Mueve el resaltado: primero por los cuadros o las filas, luego por las teclas de la derecha |
| Pulsar | Abre o cambia el elemento resaltado |
| Mantener 1 segundo y soltar | Atrás, o cancelar |
| Mantener 2.5 segundos y soltar | Inicio |
| Doble pulsación | Congela el barrido. Otra doble pulsación lo reanuda |

Después de una pulsación, el analizador espera un tercio de segundo por si llega una segunda. Es normal una pequeña pausa antes de que actúe una tecla. Con PITIDO DE TECLA activado, oirá un pitido cuando haya mantenido lo suficiente para Atrás y otro más grave cuando alcance para Inicio.

### Congelar el barrido

Haga una doble pulsación en ANTENA, PRUEBA DE CABLE o ANALIZADOR. Verá BARRIDO EN PAUSA y luego una etiqueta naranja PAUSA arriba. La lectura se queda fija mientras la anota o baja de la torre. Otra doble pulsación y verá BARRIDO EN CURSO.

**Si una lectura no cambia al mover la antena, busque primero la etiqueta PAUSA.**

El barrido también espera mientras el teclado, la lista de bandas o cualquier otro recuadro está abierto en la pantalla. Es normal y no aparece la etiqueta PAUSA. Sigue solo cuando el recuadro se cierra.

### Escribir un número

![Escribir un número](images/manual/keypad.png)

Cualquier tecla que contenga un número abre este teclado.

1. Lea a la izquierda AHORA (el valor en uso) y RANGO (lo que admite).
2. Escriba los números.
3. Pulse una unidad: **kHz** o **MHz**, o bien **cm**, **m** o **ft**. Con eso el valor queda introducido. No hay que pulsar nada más.

ACEPTAR toma el número en la unidad que aparece tras AHORA. BORRAR quita una cifra y LIMPIAR las quita todas. CANCELAR deja el valor anterior como estaba.

Si el valor está fuera de rango, oirá un pitido grave y verá RANGO con los límites. El teclado sigue abierto para que lo corrija.

**Para ajustar un valor poco a poco:** haga una doble pulsación con el teclado abierto. Se abre un recuadro pequeño con el valor y sus tamaños de PASO. Gire para cambiarlo, doble pulsación para el siguiente tamaño de paso, pulse para fijarlo, mantenga para cancelar.

### Elegir una banda

![Elegir una banda](images/manual/band-list.png)

BANDA, en ANTENA, abre esta lista. Gire hasta una banda y pulse, o tóquela. A la derecha se ve CAL o SIN CAL para cada banda, así que antes de salir ya sabe si todavía tiene que calibrar.

## 5. Calibrar

La calibración le enseña al analizador cómo son un abierto, un corto y 50 ohmios en el extremo de su cable. Todo lo que mida después parte de ese punto. Sin ella, una lectura puede ser muy errónea y aun así parecer creíble.

### Qué rango elegir

| Rango | Cubre | Úselo para |
|---|---|---|
| HF COMPLETA | 1 a 60 MHz | De 160 a 6 metros, y CB |
| VHF / UHF | 100 a 500 MHz | 2 m, 1.25 m, 70 cm, banda aérea, MURS, marina, GMRS, LoRa 433 |
| LORA / 33CM | 400 a 950 MHz | 33 cm, LoRa 868 y 915 |
| 23CM | 1200 a 1350 MHz | 23 cm |
| SOLO ESTA BANDA | La banda elegida en ANTENA, más el margen que barre a cada lado | La lectura de antena más precisa en una sola banda |
| ESTE BARRIDO | El inicio y el fin puestos en ANALIZADOR | PRUEBA DE CABLE, y todo lo que no quepa en los otros rangos |
| RANGO PROPIO | El inicio y el fin que usted escriba | Cualquier rango que no cubran los otros |

Cada rango guardado se usa en todo barrido que quepa dentro de él. Si sirve más de uno, el analizador toma el más estrecho. Usted no tiene que elegir.

**SOLO ESTA BANDA** sigue a la banda elegida en ANTENA. Elija allí la banda primero y luego calibre. La fila muestra el rango que cubrirá: para 20M, de 13.830 a 14.520 MHz. Después, arriba en ANTENA se lee CAL 20M. Solo guarda una banda, así que hacerlo en otra banda sustituye a la primera.

**RANGO PROPIO** pide el inicio, luego el fin, y pasa directamente al abierto. Ponga los números un poco por fuera de lo que va a medir. Cuando queda guardado, SIGUIENTE abre el Analizador en ese rango. RANGO PROPIO y ESTE BARRIDO comparten un solo lugar guardado: hacer uno sustituye al otro.

> **¿Viene de la 1.4.3 o anterior?** Una calibración SOLO ESTA BANDA hecha con una versión anterior termina en los bordes de la banda y no cubre el barrido. Repítala una vez. Este cambio no afecta a sus otros rangos guardados.

> **¿Actualiza desde la 1.4.9 o anterior?** Si calibró con AÑADIR PASANTE en SÍ, repita esa calibración una vez. Las versiones anteriores podían mostrar la pérdida a través de un dispositivo con un error de hasta 1 dB, más o menos. Las lecturas de antenas y cables no cambian.

### Dónde calibrar

Calibre en el punto donde se conectará lo que va a medir.

- Si mide una antena en su punto de alimentación con un latiguillo corto: ponga el abierto, el corto y la carga en el **extremo lejano del latiguillo**.
- Si mide el sistema completo, línea y antena juntas: póngalos **directamente en el puerto 1**, o en el extremo del latiguillo que va a la línea.

Si la pieza de calibración y el cable no encajan, use el adaptador hembra a hembra del kit y cambie lo menos posible para la medida.

### Paso a paso

Abra CALIBRAR desde Inicio. Deje AÑADIR PASANTE y AÑADIR AISLAM. en NO, salvo que vaya a medir S21 (vea más abajo). Luego inicie un rango:

- **Con la perilla:** gire hasta el rango y pulse.
- **Con el dedo:** toque el rango una vez para resaltarlo, compruebe que es el que quiere y tóquelo otra vez para empezar.

![Paso a paso](images/manual/cal-fresh.png)

| Paso | Ve | Haga | Después ve |
|---|---|---|---|
| 1 | ABIERTO, EN EL PUERTO 1 | Enrosque el abierto. Pulse. | MIDIENDO, un pitido corto y CORTO |
| 2 | CORTO, EN EL PUERTO 1 | Cambie al corto. Pulse. | MIDIENDO, un pitido corto y CARGA |
| 3 | CARGA, EN EL PUERTO 1 | Cambie a la carga de 50 ohmios. Pulse. | MIDIENDO, un pitido más largo y una marca verde |
| 4 | CALIBRACIÓN GUARDADA, con el rango y sus límites | Pulse SIGUIENTE para ir a ANTENA, o OTRO para el siguiente rango. | La barra superior dice ahora CAL y el nombre del rango |

![Paso a paso](images/manual/cal-attach-open.png)

*Paso 1. La flecha indica el puerto. Los tres recuadros de abajo indican por dónde va.*

![Paso a paso](images/manual/cal-done.png)

*Terminado. Si no ve la marca verde, no se guardó nada.*

Mientras diga MIDIENDO, no toque el cable. La calibración queda guardada en el analizador y sigue ahí después de apagarlo.

### Qué significan los dibujos de las piezas

![Qué significan los dibujos de las piezas](images/manual/cal-parts.png)

| Dibujo | Pieza |
|---|---|
| Tapa oscura y estrecha | ABIERTO |
| Tapa clara, tan ancha como el conector | CORTO |
| Bloque oscuro y alto con un 50 | CARGA, 50 ohmios |
| Cable curvo entre los dos puertos | PASANTE |

El nombre aparece junto a cada dibujo. Los colores cambian con la paleta. Las formas no.

| Pantalla | El dibujo muestra |
|---|---|
| Esperando a que usted actúe | La pieza que debe poner, encima del puerto y con una flecha |
| MIDIENDO | La pieza que se le pidió |
| PATRÓN INCORRECTO, con el nombre en rojo | La pieza que el analizador cree que está en el puerto. La que quiere aparece después de SE ESPERABA. |
| PATRÓN INCORRECTO, NADA | Los puertos vacíos. No encontró el cable pasante. |

El dibujo no es una foto de su kit. **Mire la marca de la propia pieza.**

### Cuando avisa de que el rango no coincide

El analizador recuerda el último barrido que hizo en una pantalla de medida. Si el rango que elige no lo cubre, le avisa. Verá:

| Ve | Cuándo |
|---|---|
| NO CUBRE SU ÚLTIMO BARRIDO | Al tocar el rango por primera vez |
| NO ES SU ÚLTIMO BARRIDO, y las frecuencias que quedan fuera | En el paso 1, antes de poner el abierto |

![Cuando avisa de que el rango no coincide](images/manual/cal-warn-step.png)

*Lo último que se midió fue 20 metros y se eligió VHF / UHF. Esa calibración no serviría en 20 metros.*

Es solo un aviso. Si va a medir otra cosa, siga. Si quería calibrar para lo que acaba de medir, mantenga la perilla para cancelar y elija un rango que lo cubra. Después de PRUEBA DE CABLE, espere el aviso en los rangos normales y use ESTE BARRIDO (sección 7).

### Cuando rechaza una pieza

El analizador compara cada pieza con las anteriores. Si en el puerto está la pieza equivocada, se lo dice.

![Cuando rechaza una pieza](images/manual/callout-calibrate.png)

| Marca | Qué es |
|---|---|
| 1 | Un dibujo de la pieza que cree que está en el puerto |
| 2 | PATRÓN INCORRECTO, en rojo |
| 3 | Lo que ve: aquí, un abierto |
| 4 | Lo que esperaba y qué hacer |
| 5 | La lectura sin corregir. Útil si informa de un problema. |
| 6 | El paso en el que está |
| 7 | **MEDIDA.** Cambie la pieza y pulse aquí para intentarlo otra vez. |
| 8 | **USAR IGUAL.** Conserva la lectura tal como está. No se ofrece en el paso CARGA cuando ve un abierto o un corto. |
| 9 | **REPETIR.** Vuelve un paso atrás. |

Un rechazo casi siempre significa que sigue puesta la pieza anterior, que la pieza está floja o que está dañada. Apriétela y pruebe otra vez antes de elegir USAR IGUAL. Si le rechaza la carga siempre, sospeche de la carga.

También comprueba la primera pieza. En el paso ABIERTO rechaza un corto o una carga. Un puerto sin nada puesto se ve casi igual que el abierto, así que el analizador no puede avisarle si olvidó ponerlo. **Mire antes de pulsar.**

Aquí pueden aparecer otros dos mensajes:

- **REVISE LA CARGA, NO ES 50 OHMIOS EN TODO.** La carga está bien en casi todo el rango y mal cerca de las frecuencias que se muestran. Apriétela o pruebe otra. Si elige USAR IGUAL, no se fíe de las lecturas cerca de esas frecuencias.
- **PATRÓN INCORRECTO EN EL PASO 1.** La carga estaba puesta en el paso ABIERTO. Pulse la perilla para volver y repetir ese paso.

### Compruebe que funcionó

Hágalo siempre. Son diez segundos.

1. Deje puesta la carga. Pulse SIGUIENTE. En ANTENA, el número grande debe estar muy cerca de 1.00, con el aviso amarillo RESPUESTA PLANA. Con una carga, ese aviso es correcto.
2. Quite la carga. El número debe pasar a >10 y debe aparecer el aviso rojo SIN CARGA.

Si la carga no da una lectura cercana a 1.00, calibre otra vez.

### Calibrar para S21

Ponga AÑADIR PASANTE en SÍ antes de elegir el rango. Tendrá un cuarto paso, PASANTE, CABLE DEL PUERTO 1 AL 2: una los dos puertos con los cables y adaptadores que usará en la prueba. Si tiene una segunda carga de 50 ohmios, póngala en el puerto 2 durante el paso CARGA. Si no, deje vacío el puerto 2.

**AÑADIR AISLAM.** es para lecturas muy bajas, como cuánto bloquea un filtro. Mide la pequeña señal que se escapa del puerto 1 al puerto 2 dentro del analizador y la quita de toda lectura S21. Al activarlo se activa también AÑADIR PASANTE, y aparece un paso más, AISLAMIENTO, después de CARGA: ponga una carga de 50 ohmios en cada puerto. Si solo tiene una, déjela en el puerto 1 y deje vacío el puerto 2. Para un vistazo rápido a un filtro puede dejarlo apagado.

![AISLAMIENTO](images/manual/cal-isolation.png)

*El paso de aislamiento, con una carga en cada puerto.*

### Cuándo repetirla

- Cambió el latiguillo o añadió un adaptador.
- El analizador pasó de un auto caliente a un campo frío.
- La carga ya no da una lectura cercana a 1.00.
- Necesita una frecuencia que ninguno de sus rangos guardados cubre.

## 6. Comprobar una antena (ANTENA)

Sirve para responder a una pregunta: ¿esta antena es buena en esta banda?

1. Desconecte la radio de la línea. Conecte la línea al puerto 1.
2. Abra ANTENA y elija BANDA.
3. Compruebe que la barra superior dice CAL y no SIN CAL.
4. Lea la etiqueta de arriba a la derecha de la gráfica y luego el número grande.

![Comprobar una antena (ANTENA)](images/manual/callout-antenna.png)

| Marca | Qué es | Qué quiere ver |
|---|---|---|
| 1 | La calibración en uso | CAL y el nombre de un rango |
| 2 | **ROE EN EL MÍNIMO.** La ROE más baja del barrido, con una palabra debajo. | BUEN AJUSTE hasta 1.5, UTILIZABLE hasta 2.0, ROE ALTA por encima de 2.0 |
| 3 | **MÍNIMO.** La frecuencia de la ROE más baja. | Cerca de donde opera |
| 4 | **Z.** La impedancia en el mínimo: resistencia y luego reactancia. | Cerca de 50 y +j0 |
| 5 | **AB 2:1.** Cuánto espectro queda por debajo de 2:1. | Suficiente para la parte de la banda que usa |
| 6 | **BORDES.** La ROE al principio y al final de la banda. | Por debajo de su límite |
| 7 | El consejo para su frecuencia objetivo | LISTA |
| 8 | **El veredicto** según su límite de ROE | OK <= 2.0 |
| 9 | Su límite de ROE, como línea roja discontinua | La curva por debajo |
| 10 | El mínimo en la curva | |
| 11 | T, su frecuencia objetivo | El mínimo cerca de esta línea |
| 12 | Los bordes de la banda. La banda es la parte sombreada entre las dos líneas de puntos. | |
| 13 | Las teclas | |

### Leer el veredicto

| Etiqueta | Significado |
|---|---|
| Verde, OK <= 2.0 | Toda la banda está en su límite o por debajo |
| Amarilla, 61% <= 2.0 | La mitad de la banda o más está por debajo de su límite |
| Roja, 27% <= 2.0 | Menos de la mitad de la banda está por debajo de su límite |
| Roja, FALLO <= 2.0 | Ninguna parte de la banda está por debajo de su límite |

Un mínimo excelente puede suspender igual. El número grande es el mejor punto del barrido. La etiqueta es la banda entera. Una antena que da 1.06 en 14.000 MHz puede pasar de 2.0 en la parte alta de la banda.

Si AB 2:1 empieza por >, el ancho de banda se sale del barrido y el valor real es mayor.

### Las gráficas

Pulse VISTA para pasar de una a otra.

| Vista | Qué muestra | Cómo es una buena |
|---|---|---|
| SWR | La ROE según la frecuencia. La escala crece sola cuando la ROE es alta. | Un valle dentro de la banda, por debajo de la línea roja |
| RL | La pérdida de retorno en dB. La línea roja discontinua es ROE 2:1. | Una muesca profunda, muy por debajo de la línea roja |
| R+JX | Resistencia y reactancia, de -150 a 150 ohmios | En el mínimo, resistencia cerca de 50 y reactancia cruzando por cero |
| SMITH | La carta de Smith. La parte clara de la curva es su banda y el círculo discontinuo es ROE 2:1. | La parte clara dentro del círculo discontinuo |

| | |
|---|---|
| ![RL](images/manual/ant-rl.png) | ![Smith](images/manual/ant-smith.png) |
| *Vista RL. La muesca coincide con el mínimo.* | *Vista SMITH. La banda queda dentro del círculo 2:1.* |

### Avisos sobre la gráfica

| Aviso | Qué está viendo | Haga esto |
|---|---|---|
| SIN CARGA, rojo | El puerto 1 está abierto | Revise el conector, la línea y el punto de alimentación. Normal si no hay nada conectado. |
| CORTO, rojo | El centro y la malla se tocan | Busque un hilo suelto en un conector o agua en la línea. Algunas antenas son un corto en continua por diseño, pero no deben verse como corto en su propia banda. |
| RESPUESTA PLANA, amarillo | Casi la misma ROE baja en todas partes | Normal con una carga ficticia. Con una antena, sospeche de una línea con muchas pérdidas. |
| SIN CAL, amarillo | Ninguna calibración guardada cubre este barrido | Calibre el rango que contiene esta banda |
| MALA CAL, rojo | Una lectura que ninguna antena puede dar | Repita la calibración y compruebe cada pieza |

| | |
|---|---|
| ![SIN CARGA](images/manual/ant-open.png) | ![RESPUESTA PLANA](images/manual/ant-load.png) |
| *Nada conectado.* | *Una carga de 50 ohmios. Es la imagen que quiere ver justo después de calibrar.* |

### Ajustar la antena

La última VISTA, AJUSTE, convierte el mínimo en una longitud. Primero ponga esto:

- **OBJETIVO MHZ:** dónde quiere la ROE más baja. Debe estar dentro de la banda.
- **LARGO DE RAMA** o **ELEMENTO:** mida el elemento real; en un dipolo, una rama. El analizador solo parte de una estimación. El consejo se calcula con este número, así que una longitud errónea da un consejo erróneo.
- **ANTENA:** DIPOLO, VERTICAL (o un hilo que se corta en el extremo) o TELESC.. Esta tecla sustituye a LÍMITE mientras está en esta vista.

![Ajustar la antena](images/manual/callout-trim.png)

| Marca | Qué es |
|---|---|
| 1 | La respuesta: MUY LARGA, MUY CORTA, LISTA o REVISAR |
| 2 | Dónde hacer el cambio. En un dipolo es en **cada** rama. |
| 3 | Cuánto hace falta para llevar el mínimo al objetivo |
| 4 | El cambio más pequeño que deja el objetivo por debajo de su límite |
| 5 | Su objetivo |
| 6 | La ventana verde: donde la ROE está ahora por debajo de su límite |
| 7 | El mínimo actual |
| 8 | El tipo de antena |

**Vaya poco a poco.** Haga el cambio menor de los que ofrece, ponga la antena donde estaba, mida otra vez y repita. Siempre puede cortar más. El consejo supone que la frecuencia sigue exactamente a la longitud. Las bobinas de carga, el metal cercano y la altura sobre el suelo alteran eso, así que los cortes siguientes pueden mover el mínimo más o menos que el primero.

Si dice que el ajuste requiere trabajo en la alimentación, el propio mínimo supera su límite. Cambiar la longitud mueve el mínimo, pero no lo hace más profundo.

La longitud y el objetivo de la banda en uso se recuerdan después de apagar.

## 7. Prueba de cable

Dos trabajos: encontrar dónde está mal un cable y saber cuánta señal pierde.

### Encontrar una falla

1. Desconecte el extremo lejano del cable de la antena o de la radio. Déjelo abierto.
2. Conecte el extremo cercano al puerto 1.
3. Abra CABLE. Pulse CABLE hasta que muestre su tipo de cable.
4. Pulse TRAMO e introduzca una distancia un poco mayor que el cable.
5. Lea la gráfica de izquierda a derecha.

![Encontrar una falla](images/manual/callout-cable.png)

*Un RG-58 de 18.3 metros con una mala unión a 7.4 metros. El extremo lejano está abierto.*

| Marca | Qué es |
|---|---|
| 1 | **PEOR FALLA.** La distancia a la reflexión más fuerte. **Con el extremo lejano abierto, normalmente es el final del cable y no una falla.** |
| 2 | Lo fuerte que es, como pérdida de retorno. Un número **menor** es una reflexión **mayor**. |
| 3 | Las tres reflexiones más fuertes, la más cercana primero |
| 4 | **RES.** Dos fallas más juntas que esto parecen una sola. Es más o menos el 1.2 por ciento del tramo. |
| 5 | El conector en el analizador |
| 6 | La mala unión |
| 7 | El extremo lejano, abierto |
| 8 | La línea de 20 dB. Un pico por encima merece una revisión. |
| 9 | Las teclas |

En un cable **bueno** debe ver un solo pico alto, a la longitud del cable, y nada por encima de la línea amarilla antes de él.

![Encontrar una falla](images/manual/cable-dtf.png)

*Un cable bueno. F2 es el extremo abierto. F1 y F3, pegados al pico grande a 37 dB, son un efecto del cálculo y no fallas. No haga caso de las marcas pegadas a un pico mucho más alto.*

| Ve | Qué significa |
|---|---|
| Un pico a la longitud correcta | El cable está bien |
| Un pico, a menos distancia que el cable | El cable está roto o en corto a esa distancia |
| Un pico a medio camino, además del final | Un empalme, un conector, un aplastamiento o agua a esa distancia |
| Un pico justo en cero | El conector del lado del analizador |
| El final a una distancia errónea en un cable que sabe que está bien | El tipo de CABLE elegido no es el correcto |
| Ningún final | TRAMO es menor que el cable, o todavía hay algo conectado en el extremo lejano |

**¿No sabe el tipo de cable?** Mida un tramo de longitud conocida del mismo cable y elija el tipo que ponga el final en su sitio. El tipo fija el factor de velocidad, que convierte el tiempo en distancia.

### Medir la pérdida

1. Deje **abierto** el extremo lejano o póngale un **corto**. Nada más.
2. Pulse VISTA hasta que diga PÉRDIDA.

![Medir la pérdida](images/manual/cable-loss.png)

El número grande es la pérdida en un sentido, cerca de 14.2 MHz. Se pone amarillo por encima de 1.5 dB y rojo por encima de 3 dB. La gráfica muestra la pérdida de 1 a 500 MHz. Un cable bueno sube en una curva suave.

| Ve | Qué significa |
|---|---|
| Una curva suave que sube con la frecuencia | Normal |
| Un rizado fuerte | Un conector o empalme refleja, o la calibración no cubre este barrido |
| Mucha más pérdida que la del fabricante | Cable viejo, mojado o de otro tipo |
| Una pérdida enorme con una carga o antena en el extremo | No es una lectura del cable. El extremo lejano debe estar abierto o en corto. |

### Calibrar para trabajos con cable

Los rangos normales no cubren los barridos de PRUEBA DE CABLE. Use ESTE BARRIDO. La única excepción es FALLAS con un tramo muy largo: desde unos 190 metros, HF COMPLETA lo cubre con cualquier cable de la lista.

1. En ANALIZADOR, ponga INICIO MHZ en 1 MHz y FIN MHZ en 500 MHz.
2. Abra CALIBRAR, elija ESTE BARRIDO y haga abierto, corto y carga.

RANGO PROPIO hace lo mismo sin pasar por el Analizador: elíjalo en CALIBRAR y escriba 1 MHz y luego 500 MHz.

Eso cubre PÉRDIDA, y cubre FALLAS con un tramo de 25 metros o más en cualquier cable de la lista. Con tramos más cortos el barrido llega más arriba. Ponga FIN MHZ al menos en el valor de esta tabla:

| Tramo | RG-58, RG-213 | RG-316 | RG-8X | LMR-240 | LMR-400 | 1/2 Heliax |
|---|---|---|---|---|---|---|
| 10 m (33 ft) | 830 | 870 | 980 | 1050 | 1070 | 1100 |
| 15 m (49 ft) | 555 | 580 | 655 | 705 | 710 | 735 |
| 25 m (82 ft) | 335 | 350 | 395 | 425 | 430 | 445 |
| 50 m (164 ft) | 170 | 180 | 200 | 215 | 215 | 225 |
| 100 m (328 ft) | 85 | 90 | 100 | 110 | 110 | 115 |

*FIN MHZ, en MHz.*

**Espere ver SIN CAL aquí hasta que lo haga.** La etiqueta de arriba sigue al barrido de cable que está en pantalla y, con tramos normales, ningún rango normal lo cubre. Cuando ESTE BARRIDO lo cubre, la etiqueta dice CAL ESTE BARRIDO. Si vuelve a SIN CAL después de cambiar TRAMO, CABLE o VISTA, el nuevo barrido llega más arriba que su calibración. Dice CAL RANGO PROPIO si escribió el rango, o si el inicio o el fin del Analizador han cambiado desde entonces.

La distancia a una falla sigue siendo útil sin calibrar. La pérdida no.

## 8. Barrido de bandas

Un vistazo a todas las bandas de un grupo. Útil para una antena multibanda, o para una antena de la que no sabe nada.

![Barrido de bandas](images/manual/callout-scan.png)

| Marca | Qué es |
|---|---|
| 1 | La banda. Pulse una fila para abrirla en ANTENA. |
| 2 | Una barra para la mejor ROE. Cuanto más larga, mejor. |
| 3 | La mejor ROE. Verde hasta 1.5, amarillo hasta 2.0, rojo por encima. |
| 4 | Dónde la encontró |
| 5 | Qué parte de la banda está por debajo de su límite |
| 6 | La rayita vertical de cada barra es su límite |
| 7 | Las teclas: GRUPO (HF, VHF/UHF, SERVICIO, LORA), REPETIR y LÍMITE |

Las filas se llenan desde arriba y al final oye un pitido. REPETIR dice BARRIENDO mientras trabaja. Barre una vez y se detiene, así que pulse REPETIR después de cambiar algo.

**Lea los dos números.** El barrido mira un poco más allá de cada borde de la banda. En la imagen, 60M tiene su mejor ROE en 5.471 MHz, que está por encima de la banda. El 0% de al lado le dice que la banda en sí no sirve.

**La etiqueta de arriba.** Mientras barre, muestra la calibración de la banda que está midiendo. Al terminar, solo muestra una calibración si un rango guardado cubre todo el grupo, como CAL HF COMPLETA. Los grupos VHF/UHF y SERVICIO son demasiado anchos para un solo rango normal, así que terminan en SIN CAL aunque todas las bandas estuvieran calibradas. Para una banda, pulse su fila y lea la etiqueta en ANTENA.

## 9. Analizador

La pantalla de uso general: cualquier inicio, cualquier fin, tres marcadores.

![Analizador](images/manual/callout-analyzer.png)

| Marca | Qué es |
|---|---|
| 1 | Qué se mide, el formato, el rango y el número de puntos |
| 2 | En SWR, la línea discontinua es 2:1 |
| 3 | Un marcador en la curva |
| 4 | Las lecturas de los marcadores. La frecuencia está a la derecha. El que está en uso se ve más claro. |
| 5 | **MEDIDA.** S11 o S21 |
| 6 | **FORMATO.** LOG MAG, SWR, SMITH, FASE o R+JX |
| 7 | **INICIO MHZ** y **FIN MHZ.** Después del inicio, el teclado pasa directamente al fin. |
| 8 | **MARCADOR** elige M1, M2 o M3. **MOVER** lo mueve. |

### S11: lo que vuelve

| Formato | Escala | Cómo es una buena |
|---|---|---|
| LOG MAG | 0 a -40 dB | Una muesca profunda. 0 dB significa que volvió todo. |
| SWR | 1 a 10 | Un valle por debajo de la línea discontinua |
| SMITH | La carta, con la impedancia, la ROE, la pérdida de retorno, la reflexión y la L o C en serie del marcador | El marcador cerca del centro |
| FASE | -180 a 180 grados | Gira al pasar por el mínimo. Un salto de -180 a 180 es la escala que da la vuelta, no una falla. |
| R+JX | Resistencia y reactancia, de -150 a 300 ohmios. La línea de puntos es el cero. | En el mínimo, resistencia cerca de 50 y reactancia cruzando por cero |

![S11: lo que vuelve](images/manual/na-smith.png)

*SMITH. El panel de la derecha es del marcador en uso. L SERIE o C SERIE es lo que habría que cancelar para llevar la reactancia a cero.*

### S21: lo que pasa a través

1. Pulse MEDIDA. Verá CONECTE EL DISPOSITIVO DEL PUERTO 1 AL 2.
2. **El rango salta a 100 a 200 MHz.** Vuelva a poner INICIO MHZ y FIN MHZ para su dispositivo.
3. Conecte el dispositivo entre los puertos.

![S21: lo que pasa a través](images/manual/na-s21.png)

*Un filtro pasabanda de 2 metros. M1 encuentra solo el punto más alto: 1.2 dB de pérdida en 146 MHz. El ruido cerca de -70 dB a ambos lados es lo más bajo a lo que llega este ejemplo.*

La parte alta de la gráfica, 0 dB, significa que no se pierde nada. Antes de fiarse de un número, una los dos cables directamente: la curva debe quedar en 0 dB. Si no, calibre con AÑADIR PASANTE en SÍ.

No conecte la salida de un amplificador al puerto 2 sin suficiente atenuación en medio. Al volver a S11, el rango queda de 1 a 60 MHz.

### Marcadores

- M1 empieza en AUTO y sigue a la mejor ROE, o al punto más alto en S21. M2 y M3 empiezan a un cuarto y a tres cuartos del barrido.
- Para mover uno: pulse MARCADOR para elegirlo, pulse MOVER y gire. El valor aparece en una franja bajo la gráfica para que la curva siga a la vista. La curva se queda quieta mientras gira. Pulse para fijarlo y el barrido sigue.
- Una vez movido, el marcador se queda en esa frecuencia. Para devolver los tres a AUTO, pulse MEDIDA dos veces. Eso también restablece el rango.

![Marcadores](images/manual/na-marker.png)

### Por encima de 810 MHz

Una etiqueta amarilla indica el 5º armónico. El analizador trabaja con una señal mucho más débil, así que la curva es más irregular. Fíese de la forma y tenga cuidado con las diferencias pequeñas.

INICIO MHZ, FIN MHZ y los marcadores vuelven a sus valores iniciales al apagar.

### Prueba de filtro

Responde a una pregunta: ¿qué deja pasar este filtro y qué bloquea? Ábrala con el cuadro PRUEBA DE FILTRO en Inicio.

1. Calibre un rango que contenga el filtro, con AÑADIR PASANTE en SÍ (sección 5).
2. Conecte el filtro entre el puerto 1 y el puerto 2.
3. Ponga INICIO MHZ y FIN MHZ de modo que se vea lo que deja pasar y lo que bloquea. Empieza en 1 a 60 MHz.
4. Lea el nombre del filtro y luego los números de debajo.
5. Pulse ZOOM para ajustar la gráfica al filtro. Pulse otra vez para volver.

![Prueba de filtro](images/manual/filter-check.png)

*Un filtro de paso banda de 2 metros. La curva brillante es S21, lo que pasa. La fina es S11, lo que vuelve.*

| Lectura | Qué le dice |
|---|---|
| dB PÉRDIDA MÍNIMA | La pérdida donde mejor pasa. Verde hasta 1 dB, amarillo hasta 3 dB, rojo por encima. |
| INFERIOR MHz, SUPERIOR MHz, CORTE MHz | Donde pierde 3 dB más que en su mejor punto |
| ANCHO MHz, CENTRO MHz | La distancia entre los dos bordes y el punto medio |
| -20 dB EN, ANCHO 20 dB | Donde bloquea el 99 por ciento de la potencia |
| A 2X CORTE, A MEDIO CORTE | Cuánto ha bajado al doble del corte (paso bajo) o a la mitad (paso alto) |
| FONDO EN, PROFUNDIDAD | En una muesca: dónde bloquea más y cuánto |
| ROE EN MARCADOR | La ROE que ve su radio. Use MARCADOR para leer cualquier frecuencia. |

El analizador averigua solo si el filtro es PASO BAJO, PASO ALTO, PASO BANDA o MUESCA. Si se equivoca, normalmente porque el barrido muestra solo una parte del filtro, elija usted TIPO DE FILTRO.

GUARDAR escribe un archivo `.s2p` con S11 y S21. El analizador mide en un solo sentido, así que S12 y S22 son ceros en el archivo.

## 10. Guardar resultados y sacarlos

ANTENA, PRUEBA DE CABLE y PRUEBA DE FILTRO tienen la tecla GUARDAR. El Analizador no.

1. Pulse GUARDAR. Verá GUARDADO y un nombre, por ejemplo GUARDADO ANT-20M-004. Los resultados de cable también empiezan por ANT, seguido del tipo de cable. Los caracteres que no caben en un nombre de archivo se cambian por un guion, así que 1/2 HELIAX se guarda como ANT-1-2-HELI-005.
2. Abra REGISTRO desde Inicio para ver los nombres de los archivos guardados. La lista muestra los nueve primeros. Es solo una lista. Pulsar una fila no hace nada.

![Guardar resultados y sacarlos](images/manual/saved.png)

Para copiar los archivos a una computadora, siga los mismos pasos que para actualizar: apague, conecte el USB-C, mantenga la perilla y encienda. Los archivos `.s1p` están en el disco. Son archivos Touchstone normales, que abren la mayoría de los programas de analizadores y antenas, y contienen el barrido completo: 101 o 201 puntos de S11.

**Anote qué midió.** El analizador no pone fecha, hora ni notas en el archivo.

**Cópielos a menudo.** Cada archivo nuevo recibe el número siguiente al más alto del disco, y al guardar nunca se sustituye un archivo que ya existe. Puede borrar los que quiera, en cualquier orden.

## 11. Ajustes

![Ajustes](images/manual/settings.png)

Pulse una fila para cambiarla. Cada cambio se guarda al momento.

| Fila | Opciones | Notas |
|---|---|---|
| IDIOMA | English, Español, Deutsch, Français, 中文, 日本語, Italiano, Português | Todos menos el inglés necesitan `STATIO.LNG` en el disco |
| COLORES | Field, Desert, Woodland, Navy, Urban, Daylight, Nebula, Signal | Solo cambia el aspecto |
| LUZ | NORMAL, NOCHE, SOL | NOCHE es rojo tenue y conserva su visión nocturna. SOL es negro sobre blanco, para el resplandor. |
| UNIDADES | METROS, CM, MM, PIES | Longitudes y distancias. Con MM, PRUEBA DE CABLE muestra centímetros, porque no puede ver más fino. |
| CABLE PREDETERMINADO | Siete tipos | Es la misma elección que CABLE en PRUEBA DE CABLE |
| SENTIDO DE LA PERILLA | NORMAL, INVERTIDA | Si el resaltado se mueve al revés |
| PITIDO DE TECLA | SÍ, NO | |
| PUNTOS | 101, 201 | 201 da más detalle y cada barrido tarda el doble. El barrido de bandas usa siempre 101. Por USB puede tener hasta 1001 (sección 15). |
| LÍMITE DE ROE | 1.1 a 5.0 | La línea entre aprobado y fallo. Es el mismo límite en todas las pantallas. |

VALORES INICIALES restablece los colores, la luz, las unidades, el cable, la perilla, el pitido, los puntos y el límite. No toca su idioma ni sus calibraciones.

| | |
|---|---|
| ![NOCHE](images/manual/night.png) | ![SOL](images/manual/sun.png) |
| *NOCHE* | *SOL* |

### Calibración táctil

Hágalo si el toque cae al lado de la tecla que quería. Abra Ajustes, pulse TÁCTIL, CALIBRAR y toque el centro de cada una de las cuatro cruces con un lápiz táctil, o con la punta del dedo si no tiene. El lápiz es más exacto. Después toque una quinta cruz para comprobar. Si un toque falla, la pantalla vuelve a pedir esa cruz. Nada cambia hasta que ese último toque cae en su sitio. Pulse la perilla para salir sin guardar. Si el toque está muy desviado, también puede llegar a TÁCTIL, CALIBRAR con la perilla.

![Calibración táctil](images/manual/touch-calibration.png)

### El panel de la derecha

| Elemento | Qué es |
|---|---|
| **HARDWARE** | El analizador para el que está hecho este firmware: DeepVNA 101, HW 3.2. No se lee de su equipo, así que no demuestra qué placa tiene. |
| **ID DEL EQUIPO** | 24 letras y números que pertenecen al procesador interno. No hay dos iguales. |

El ID DEL EQUIPO sirve para distinguir un analizador de otro cuando pide ayuda. **No** es el número de serie de la caja ni de la etiqueta. El de la imagen es inventado.

### Las dos líneas de abajo

**FIRMWARE** es la versión que está usando.

**HARDWARE**, en la línea de abajo, es una autoprueba que se actualiza más o menos cada segundo. Debe ver:

| Elemento | Correcto |
|---|---|
| CODEC | Un número de unos 1000/S o más, y no NO DATA |
| REF, SIG | Los dos bastante por encima de cero |
| SI5351, AIC | OK |
| ADC | Dos números que no sean cero |
| LCD | NT35510 o RM68120. Los dos son normales. Es el panel de pantalla con el que se fabricó su equipo. |

Si algo está mal, anote la línea entera e inclúyala cuando informe del problema.

## 12. Todos los mensajes y qué hacer

| Mensaje | Significado | Haga esto |
|---|---|---|
| BARRIENDO | Espera el primer barrido | Espere. Si no desaparece, busque la etiqueta PAUSA. |
| BARRIDO EN PAUSA / BARRIDO EN CURSO | Hizo una doble pulsación | Otra doble pulsación lo cambia de nuevo |
| SIN CAL | Ninguna calibración guardada cubre este barrido | Calibre un rango que lo contenga |
| NO CUBRE SU ÚLTIMO BARRIDO / NO ES SU ÚLTIMO BARRIDO | El rango que eligió calibrar no contiene lo último que midió | Elija uno que sí, o siga si va a medir otra cosa (sección 5) |
| SIN CARGA | El puerto 1 ve un abierto | Revise las conexiones |
| CORTO | El puerto 1 ve un corto | Busque un hilo suelto en los conectores |
| RESPUESTA PLANA | ROE baja en todas partes | Normal con una carga ficticia |
| REVISAR, Sin mínimo útil | Abierto, corto, plana, una ROE mínima mayor que 10 o una lectura imposible: no hay nada que aconsejar | Revise el cable, el punto de alimentación y la banda |
| CORTAR, ALARGAR, RECOGER o EXTENDER y una longitud | El cambio que lleva el mínimo a su objetivo | Vea "Ajustar la antena" en la sección 6 |
| SIN CAL PASANTE | PRUEBA DE FILTRO: este rango se calibró sin pasante, así que la pérdida no es exacta | Calibre el rango con AÑADIR PASANTE en SÍ (sección 5) |
| SIN SEÑAL | PRUEBA DE FILTRO: nada pasa del puerto 1 al puerto 2 | Conecte el filtro, o amplíe el barrido hasta la parte que deja pasar |
| SIN CORTE | PRUEBA DE FILTRO: todo el barrido pasa más o menos igual | Amplíe INICIO MHZ y FIN MHZ. Normal si solo hay un cable entre los puertos. |
| MALA CAL, Lectura imposible | Una lectura que ninguna antena puede dar | Repita la calibración (sección 5) |
| PATRÓN INCORRECTO, SE ESPERABA ... | La pieza del puerto no parece la correcta | Cámbiela o apriétela y pulse MEDIDA |
| REVISE LA CARGA, NO ES 50 OHMIOS EN TODO | La carga falla en una parte del rango | Apriétela o pruebe otra (sección 5) |
| CALIBRACIÓN CANCELADA | Salió antes de terminar | No se guardó nada. Empiece otra vez. |
| CALIBRACIÓN GUARDADA | Hecho | Compruébelo con la carga (sección 5) |
| VIEJO, REPETIR | ESTE BARRIDO se guardó para un rango que ya no cubre el del Analizador | Normal después de cambiar INICIO MHZ o FIN MHZ, o de apagar y encender. La antigua sigue sirviendo para los barridos que quepan en ella. |
| RANGO y dos números | El valor escrito está fuera de rango | Escriba uno que esté dentro |
| CONECTE EL DISPOSITIVO DEL PUERTO 1 AL 2 | Eligió S21 | Conéctelo y ponga INICIO MHZ y FIN MHZ |
| SOLO PUERTO 1 | Volvió a S11 | Nada |
| SOBRE 810 MHZ: 5º ARMÓNICO, MENOS SEÑAL | Un recordatorio | Espere una curva más irregular |
| GUARDADO y un nombre | El archivo está en el analizador | Nada |
| NO SE PUDO GUARDAR | El archivo no se escribió | Vea la sección 13 |
| COPIE STATIO.LNG AL DISCO DEL EQUIPO | Falta el archivo de idiomas | Cópielo como en la sección 2 |
| VALORES RESTAURADOS | Pulsó VALORES INICIALES | Nada |

## 13. Solución de problemas

| Problema | Pruebe esto, en orden |
|---|---|
| La lectura no cambia | Busque la etiqueta PAUSA. Doble pulsación. Si hay un teclado o una lista abiertos, ciérrelos. |
| Tocar un rango en CALIBRAR no lo inicia | Tóquelo otra vez. El primer toque solo lo resalta. |
| La ROE parece errónea | Busque SIN CAL. Luego ponga la carga: debe leer cerca de 1.00. Si no, calibre otra vez. |
| La ROE cambia al tocar o mover el cable | Apriete los conectores. Si sigue cambiando, el exterior del coaxial forma parte de la antena. Añada un choque en el punto de alimentación y mida otra vez. |
| El mínimo está muy lejos de la banda | Pruebe BARRIDO BANDAS, o un barrido ancho en ANALIZADOR, para encontrar dónde está realmente la antena |
| La ROE es buena pero la antena no recibe nada | La pérdida de una línea larga o mojada hace que cualquier ROE parezca mejor. Mida la pérdida en PRUEBA DE CABLE, o mida en el punto de alimentación. |
| La lectura salta | Un transmisor fuerte cercano puede entrar en el puerto 1. Muévase o espere a que termine. |
| La calibración rechaza una pieza | Apriete la pieza. Compruebe que quitó la anterior. Use REPETIR para medir otra vez el abierto. |
| NO SE PUDO GUARDAR | El disco puede estar lleno. Copie los archivos, bórrelos y guarde otra vez. |
| El idioma no cambia | Copie `STATIO.LNG` otra vez, expulse el disco y reinicie |
| El toque cae en otro sitio | Ajustes, TÁCTIL, CALIBRAR (sección 11). Mientras tanto use la perilla. Lo hace todo. |
| La perilla va al revés | AJUSTES, SENTIDO DE LA PERILLA |
| La batería muestra dos guiones | No tiene lectura. El analizador funciona igual. Reinícielo. |
| El analizador no arranca después de actualizar | Copie el archivo otra vez como en la sección 2, o vuelva al firmware de fábrica |

¿Sigue sin funcionar? Abra un [issue](https://github.com/STATIO-OS/STATIO-VNA/issues). Incluya la versión, la línea HARDWARE, qué conectó, qué hizo y qué vio. Lo que más ayuda es una foto de la pantalla.

## 14. Límites conocidos de la 1.5.0

| Límite | Qué hacer |
|---|---|
| Los rangos normales no cubren PRUEBA DE CABLE, salvo con tramos muy largos | Calibre ESTE BARRIDO (sección 7) |
| La etiqueta al final de un barrido VHF/UHF o SERVICIO dice SIN CAL | Abra la banda en ANTENA y lea allí la etiqueta |
| SOLO ESTA BANDA guarda una sola banda | Use HF COMPLETA u otro rango completo para cubrir varias |
| REGISTRO muestra nueve nombres y ningún detalle | Lea los archivos en una computadora |
| RANGO PROPIO y ESTE BARRIDO comparten un lugar guardado | Se conserva el último que hizo |
| 101 o 201 puntos en pantalla | Estreche el barrido para ver el detalle, o lea hasta 1001 puntos por USB (sección 15) |
| Por encima de 810 MHz hay menos señal, y las lecturas aún se están comparando con el firmware de fábrica | Tómelas como orientación |
| Las calibraciones y los archivos no llevan fecha | Tome notas |

## 15. Referencia

### La ROE en números sencillos

| ROE | Pérdida de retorno | Potencia reflejada | En la práctica |
|---|---|---|---|
| 1.0 | Más de 40 dB | 0% | Ajuste perfecto. Solo lo da una carga. |
| 1.2 | 20.8 dB | 0.8% | Excelente |
| 1.5 | 14.0 dB | 4% | Buena. No hay motivo para seguir ajustando. |
| 2.0 | 9.5 dB | 11% | Utilizable. Algunas radios empiezan a reducir potencia por aquí. |
| 3.0 | 6.0 dB | 25% | Use un acoplador o arregle la antena |
| 5.0 | 3.5 dB | 44% | Arregle la antena |
| 10 | 1.7 dB | 67% | Algo está mal |

**Pérdida de retorno: un número mayor es un ajuste mejor.** Indica cuánto queda la reflexión por debajo de la señal enviada. Con 20 dB vuelve muy poco. Con 2 dB vuelve la mayor parte.

### Bandas

| Grupo | Bandas |
|---|---|
| HF | 160M 1.8 a 2.0, 80M 3.5 a 4.0, 60M 5.3305 a 5.4065, 40M 7.0 a 7.3, 30M 10.1 a 10.15, 20M 14.0 a 14.35, 17M 18.068 a 18.168, 15M 21.0 a 21.45, 12M 24.89 a 24.99, 10M 28.0 a 29.7, 6M 50 a 54 |
| VHF/UHF | 2M 144 a 148, 1.25M 222 a 225, 70CM 420 a 450, 33CM 902 a 928, 23CM 1240 a 1300 |
| SERVICIO | CB 26.965 a 27.405, AIR 118 a 137, MURS 151.82 a 154.6, MARINE 156 a 162.025, GMRS 462.55 a 467.725 |
| LORA | 433.05 a 434.79, 863 a 870, 902 a 928 |

*En MHz. Son rangos de medida, no permiso para transmitir. Consulte las normas de su país.*

### Tipos de cable

> **Solo como referencia.** Son valores típicos. El valor real es el que da el fabricante del cable para el número de pieza exacto impreso en la cubierta. Los cables vendidos con el mismo nombre pueden variar, sobre todo el RG-8X.

| Tipo | Factor de velocidad |
|---|---|
| RG-58, RG-213 | 0.66 |
| RG-316 | 0.695 |
| RG-8X | 0.78 |
| LMR-240 | 0.84 |
| LMR-400 | 0.85 |
| 1/2 Heliax | 0.88 |

El analizador usa estos mismos valores para el ajuste CABLE. Si el valor del fabricante es distinto, la distancia correcta es la lectura x el valor del fabricante / el valor de esta tabla.

### Límites

| | |
|---|---|
| Frecuencia | 50 kHz a 1350 MHz |
| Puntos | 101 o 201 en pantalla, hasta **1001** con el comando USB `scan` |
| Tramo en PRUEBA DE CABLE | 5 a 200 m |
| Longitud del elemento | 1 cm a 200 m |
| Calibraciones guardadas | Seis: cuatro rangos, esta banda, y este barrido o un rango propio |

### Consola USB

Con el analizador encendido normalmente y el USB conectado, responde como un puerto serie. Los comandos más útiles:

| Comando | Respuesta |
|---|---|
| `version` | La versión del firmware |
| `info` | El equipo y su rango |
| `vbat` | La batería en milivoltios |
| `scan {start Hz} {stop Hz} [points] [outmask]` | Un barrido. Sume los números de outmask: 1 frecuencia, 2 S11, 4 S21. Para los tres, use 7. Sin outmask barre, pero no envía lecturas. |

Por ejemplo, `scan 14000000 14350000 101 3` envía 101 líneas de frecuencia y S11 para 20 metros.

Para el máximo detalle, pida 1001: `scan 14000000 14350000 1001 3`. Sirve cualquier número de 1 a 1001, sea cual sea el ajuste PUNTOS. El analizador barre 101 puntos cada vez, así que 1001 puntos tardan unas diez veces más que 101.

### Palabras

| Palabra | Significado |
|---|---|
| S11 | La parte de la señal que vuelve a salir por el puerto 1 |
| S21 | La parte que pasa del puerto 1 al puerto 2 |
| ROE (SWR) | Lo bueno que es el ajuste. 1 es perfecto. |
| Pérdida de retorno (RL) | Lo mismo en dB. Cuanto mayor, mejor. |
| R, X | Resistencia y reactancia. Juntas forman la impedancia. +j es inductiva, -j es capacitiva. |
| Mínimo | La frecuencia con la ROE más baja |
| Patrón | Un abierto, corto o carga que se usa para calibrar |
| Pasante | Una conexión directa del puerto 1 al puerto 2 |
| Factor de velocidad | Lo rápido que viaja una señal en el cable, comparado con la luz |
| Armónico | Un múltiplo de la señal que genera el analizador. Lo usa para llegar a frecuencias más altas. |

<div class="card">

## 16. Tarjeta rápida

**Perilla:** girar para mover · pulsar para elegir · mantener 1 s, atrás · mantener 2.5 s, inicio · doble pulsación, congelar

**Siempre**

1. Radio desconectada de la línea. Descargue la estática.
2. Calibre en el extremo del cable: abierto, corto, carga.
3. Compruébelo: la carga lee cerca de 1.00.
4. Conecte y mida. Busque CAL arriba, y ninguna etiqueta PAUSA.

| Tarea | Abra | Si va bien |
|---|---|---|
| ¿Es buena esta antena? | ANTENA, elija BANDA | Etiqueta verde OK, mínimo cerca del objetivo |
| ¿En qué bandas es buena? | BARRIDO BANDAS | Barras largas, porcentaje alto |
| ¿Dónde está mal el cable? | CABLE, vista DTF, extremo lejano abierto | Un pico, a la longitud del cable |
| ¿Cuánto pierde? | CABLE, vista PÉRDIDA, extremo lejano abierto | Una curva suave cerca del valor del fabricante |
| ¿Funciona el filtro? | PRUEBA DE FILTRO | Cerca de 0 dB donde debe dejar pasar |

| Si ve | Piense en |
|---|---|
| SIN CAL | Calibrar |
| SIN CARGA | Sin conectar, o roto |
| CORTO | Un hilo suelto o agua |
| RESPUESTA PLANA | Carga ficticia, o una línea con muchas pérdidas |
| PAUSA | Congelado. Doble pulsación. |

</div>

---

STATIO VNA es software libre con licencia GPL-3.0, basado en NanoVNA-F de BH5HNU, con agradecimiento a Leon Huang, de DeepElec. Anthony "K4DIA" Pelfanio.
