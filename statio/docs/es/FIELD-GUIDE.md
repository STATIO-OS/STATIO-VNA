# Guía de campo del DeepVNA 101

Qué debe ver, cuándo debe verlo y qué significa si no lo ve.

Esta guía es para cualquiera que tenga un DeepVNA 101, con el **firmware de fábrica** o con **STATIO VNA**. Las medidas son las mismas. Solo cambian los botones, así que cada tarea muestra los dos.

**Sobre los pasos de fábrica.** Los nombres de los menús vienen del manual de DeepElec y del código publicado de NanoVNA-F, del que nació el DeepVNA 101. Aquí se dan en inglés. Las versiones de fábrica varían, así que la suya puede usar otro nombre o tenerlo en otro menú. Si algo no coincide con su pantalla, siga el manual de DeepElec para el botón y esta guía para el resultado.

STATIO VNA tiene su propio [Manual de usuario](USER-MANUAL.md) completo.

*Traducción de la guía en inglés. Si hay diferencias, vale la versión en inglés. Si encuentra un error, avise en [Issues](https://github.com/STATIO-OS/STATIO-VNA/issues).*

## Contenido

1. [¿Qué firmware tengo?](#1-qué-firmware-tengo)
2. [Las cuatro imágenes que hay que conocer](#2-las-cuatro-imágenes-que-hay-que-conocer)
3. [Orientarse en el firmware de fábrica](#3-orientarse-en-el-firmware-de-fábrica)
4. [Antes de cada medida](#4-antes-de-cada-medida)
5. [Calibre y compruébelo](#5-calibre-y-compruébelo)
6. [Tarea: comprobar una antena](#6-tarea-comprobar-una-antena)
7. [Tarea: ajustar una antena](#7-tarea-ajustar-una-antena)
8. [Tarea: probar un cable coaxial](#8-tarea-probar-un-cable-coaxial)
9. [Tarea: probar una carga ficticia](#9-tarea-probar-una-carga-ficticia)
10. [Tarea: probar un filtro](#10-tarea-probar-un-filtro)
11. [Cuando algo se ve mal](#11-cuando-algo-se-ve-mal)
12. [Registro de la antena](#12-registro-de-la-antena)
13. [Tarjeta de bolsillo](#13-tarjeta-de-bolsillo)

---

## 1. ¿Qué firmware tengo?

Encienda y mire la primera pantalla después del arranque.

| Ve | Tiene |
|---|---|
| Una gráfica con varias curvas, de inmediato | Firmware de fábrica |
| Seis cuadros grandes: ANTENA, CABLE, BARRIDO BANDAS, ANALIZADOR, CALIBRAR, PRUEBA DE FILTRO | STATIO VNA |

Los dos se instalan igual y puede cambiar de uno a otro. Para seguir esta guía sirve cualquiera.

## 2. Las cuatro imágenes que hay que conocer

Aprenda estas cuatro y sabrá de un vistazo si una lectura tiene sentido. Valen para cualquier analizador.

![Las cuatro imágenes que hay que conocer](images/manual/known-pictures.png)

| Conectado al puerto 1 | ROE | Pérdida de retorno (LOGMAG) | Carta de Smith |
|---|---|---|---|
| **Nada, o un abierto** | Se sale por arriba | Plana en 0 dB | Un punto en el extremo **derecho** |
| **Un corto** | Se sale por arriba | Plana en 0 dB | Un punto en el extremo **izquierdo** |
| **Una carga de 50 ohmios** | Plana, muy cerca de 1 | Plana, muy abajo, a menudo -35 dB o menos | Un punto en el **centro** |
| **Una antena** | Un valle | Una muesca | Una curva que pasa cerca del centro |

De aquí salen dos cosas:

- **Un abierto y un corto se ven igual en una gráfica de ROE.** Solo los distingue la carta de Smith, o las palabras en la pantalla de STATIO.
- **Con un tramo de cable en medio, los puntos del abierto y del corto se estiran en un arco** por el borde exterior. Es el cable, y es normal.

## 3. Orientarse en el firmware de fábrica

### Abrir el menú

Pulse la perilla, o toque el lado derecho de la gráfica. Gire la perilla para moverse por el menú y pulse para elegir, o toque el elemento. BACK sube un nivel.

### Dónde está cada cosa

| Para esto | Mire en | Elementos |
|---|---|---|
| Poner las frecuencias | STIMULUS | START, STOP, CENTER, SPAN |
| Congelar el barrido | STIMULUS | PAUSE SWEEP |
| Elegir qué muestra una curva | DISPLAY, FORMAT | LOGMAG, PHASE, DELAY, SMITH, SWR y otros |
| Elegir S11 o S21 para una curva | DISPLAY, CHANNEL | S11 REFLECT, S21 THROUGH |
| Mostrar u ocultar curvas | DISPLAY, TRACE | TRACE 0 a TRACE 3 |
| Cambiar la escala vertical | DISPLAY, SCALE | SCALE/DIV, REFERENCE POSITION |
| Mostrar u ocultar marcadores | MARKER | SELECT MARKER, 1 a 4 |
| Ampliar en un marcador | MARKER | START, STOP, CENTER, SPAN, cada uno con una flecha |
| Calibrar | CAL | CALIBRATE, RESET, CORRECTION |
| Guardar y cargar una calibración | RECALL/SAVE, o dentro de CAL | SAVE 0 a 4, RECALL 0 a 4 |
| Corregir la pantalla táctil, cambiar el idioma | DISPLAY o CONFIG | TOUCH CAL, LANGSET |

FORMAT, SCALE y CHANNEL cambian solo la **curva activa**. En el manual de DeepElec, la curva activa es la que tiene el nombre sobre fondo de color. Si cambia la línea equivocada, elija primero la curva.

### Las letras del borde izquierdo

Estas letras pequeñas son la única señal de que hay una calibración en uso.

| Letras | Significado |
|---|---|
| **C0** a **C4** | Está en uso la calibración de esa posición, en el rango para el que se hizo |
| **c0** a **c4**, con c minúscula | La posición está en uso, pero cambió el rango. Los valores entre puntos son estimados. |
| **C\*** | Hay una calibración en uso, pero modificada o sin guardar |
| **D R S T X** | Las correcciones que se aplican. D, R y S vienen del abierto, el corto y la carga. T viene del pasante y X del aislamiento. |
| **Nada** | No hay calibración. No se fíe de los números. |

STATIO VNA lo dice con palabras arriba: CAL y el nombre del rango, o SIN CAL.

### Una pantalla despejada para antenas

La pantalla inicial de fábrica muestra más de lo que necesita para una antena. Para simplificarla:

1. DISPLAY, TRACE: apague todas las curvas menos una.
2. DISPLAY, CHANNEL: S11 REFLECT.
3. DISPLAY, FORMAT: SWR.

**Debe ver** una sola línea. Sin nada conectado, está en la parte alta de la pantalla.

## 4. Antes de cada medida

| Compruebe | Por qué |
|---|---|
| La radio está desconectada de la línea | Transmitir hacia el analizador lo destruye |
| Unió un momento el centro de la línea con su malla | La estática puede dañar el puerto 1 |
| No hay tormenta cerca | Entonces nunca conecte una antena exterior |
| Los conectores están apretados a mano. Gire la tuerca, no la pieza. | Los conectores flojos son la causa más común de lecturas extrañas |
| La batería tiene carga | |
| Sabe qué rango de frecuencias necesita | Se calibra para ese rango |

## 5. Calibre y compruébelo

**Ponga primero el rango de frecuencias y luego calibre.** Calibre en el punto donde se conectará la antena o el cable: en el extremo de su latiguillo, si usa uno.

| Paso | Firmware de fábrica | STATIO VNA | Qué debe ver |
|---|---|---|---|
| Elegir el rango | STIMULUS, START y STOP | CALIBRAR, elija un rango | |
| Borrar la anterior | CAL, RESET | No hace falta | Fábrica: desaparecen las letras de la izquierda |
| Empezar | CAL, CALIBRATE | Pulse el rango, o tóquelo dos veces | STATIO avisa si el rango no cubre su último barrido |
| Abierto en el puerto 1 | Espere 3 segundos. OPEN. | Pulse | Fábrica: el resaltado pasa al siguiente elemento. STATIO: pide la siguiente pieza. |
| Corto en el puerto 1 | Espere 3 segundos. SHORT. | Pulse | Lo mismo |
| Carga en el puerto 1 | Espere 3 segundos. LOAD. | Pulse | Lo mismo. STATIO termina aquí con una marca verde. |
| Aislamiento, solo para S21 | Carga en el puerto 1 y en el puerto 2, o puerto 2 vacío. ISOLN. | AÑADIR AISLAM. en SÍ antes de empezar | |
| Pasante, solo para S21 | Cable del puerto 1 al puerto 2. THRU. | AÑADIR PASANTE en SÍ antes de empezar | |
| Guardar | DONE y luego SAVE 0 a 4 | Automático | Fábrica: aparecen letras a la izquierda, como C0 D R S |

El firmware de fábrica acepta lo que haya en el puerto, aunque sea la pieza equivocada, y no avisa. STATIO VNA comprueba el corto y la carga. **Ninguno de los dos puede comprobar el abierto por usted.**

### Compruébelo siempre

| Haga esto | Debe ver | Si no |
|---|---|---|
| Deje la carga puesta | ROE muy cerca de 1.00. El punto de Smith está en el centro. | Calibre otra vez |
| Quite la carga | La ROE se sale por arriba. El punto salta a la derecha. | Calibre otra vez |
| Ponga el corto | La ROE se sale por arriba. El punto salta a la izquierda. | Calibre otra vez |

Si las tres están bien, créale al analizador. Si alguna está mal, no mida nada todavía.

## 6. Tarea: comprobar una antena

| Paso | Firmware de fábrica | STATIO VNA |
|---|---|---|
| 1 | Ponga START y STOP un poco más anchos que la banda. Para 20 metros, de 13.8 a 14.6 MHz. | ANTENA y luego BANDA |
| 2 | Busque las letras C a la izquierda | Busque CAL arriba |
| 3 | Conecte la antena al puerto 1 | Lo mismo |
| 4 | Encienda un marcador. Gire la perilla para llevarlo al punto más bajo. | El mínimo ya viene marcado |
| 5 | Lea la ROE y la frecuencia en el marcador | Lea el número grande y la etiqueta OK o FALLO <= |

![Tarea: comprobar una antena](images/manual/callout-antenna.png)

*STATIO VNA. En el firmware de fábrica verá el mismo valle, sin el sombreado de la banda ni el veredicto.*

### Lo que dice la forma

| Ve | Significa |
|---|---|
| Un valle dentro de la banda, con el fondo por debajo de 1.5 | Una buena antena, sintonizada donde la quiere |
| Un valle, pero a una frecuencia demasiado baja | La antena es demasiado larga |
| Un valle, pero a una frecuencia demasiado alta | La antena es demasiado corta |
| Un valle en su sitio, con el fondo por encima de 2 | Longitud correcta, impedancia incorrecta. Revise el punto de alimentación, el balun, los radiales y la altura. |
| Un valle muy estrecho | Normal en una antena corta o cargada, como un látigo móvil |
| Varios valles | Normal en una antena multibanda |
| Ningún valle, ROE alta en todas partes | Nada conectado, una rotura, un corto o la banda equivocada |
| Ningún valle, ROE baja en todas partes | Una carga ficticia, o una línea con tantas pérdidas que oculta la antena |
| Ondulaciones regulares en la curva | Una línea larga con una desadaptación al final, o un mal conector en la línea |

### ¿Es buena esa ROE?

| ROE | Pérdida de retorno | Potencia reflejada | Qué hacer |
|---|---|---|---|
| 1.5 o menos | 14 dB o más | 4% o menos | Pare. Ya está. |
| 2.0 | 9.5 dB | 11% | Vale para la mayoría de las radios |
| 3.0 | 6.0 dB | 25% | Use un acoplador, o trabaje en la antena |
| Más de 5 | Menos de 3.5 dB | Más del 44% | Encuentre primero la falla |

**Pérdida de retorno: un número mayor es un ajuste mejor.** Indica cuánto queda la reflexión por debajo de la señal enviada.

**La línea puede engañarle.** La pérdida del coaxial hace que la ROE del lado de la radio parezca mejor que en la antena. Si una antena parece buena pero no funciona, pruebe el cable (sección 8) o mida en el punto de alimentación.

## 7. Tarea: ajustar una antena

1. Mida la antena como en la sección 6. Anote el mínimo.
2. Calcule el cambio, para un hilo o látigo sencillo:

   **longitud nueva = longitud anterior x frecuencia del mínimo / frecuencia deseada**

3. Haga más o menos la mitad de ese cambio. Ponga la antena donde estaba, aléjese y mida otra vez.
4. Repita hasta que el mínimo esté donde lo quiere.

**Ejemplo.** Cada rama de un dipolo mide 5.00 m. El mínimo está en 14.000 MHz y lo quiere en 14.250. La longitud nueva es 5.00 x 14.000 / 14.250 = 4.91 m, así que a cada rama le sobran unos 9 cm. Corte primero 4 o 5 cm de cada rama y mida.

En STATIO VNA, la vista AJUSTE de ANTENA hace esta cuenta por usted.

| Debe ver | Si no |
|---|---|
| El mínimo **sube** al acortar | Midió antes de ponerla en su sitio, o esa parte no controla esta banda |
| El mínimo **baja** al alargar | Lo mismo |
| El mínimo se mueve más o menos lo calculado | Las bobinas de carga y el metal cercano alteran la cuenta. Vaya en pasos más pequeños. |

Doble el hilo sobre sí mismo antes de cortarlo. Siempre puede desdoblarlo.

## 8. Tarea: probar un cable coaxial

### Prueba rápida

Calibre y conecte el extremo cercano del cable al puerto 1. Haga esto, por turno, en el extremo lejano.

| En el extremo lejano | Debe ver | Si no |
|---|---|---|
| Una carga de 50 ohmios | ROE cerca de 1 en todo el rango | Un mal conector, un cable dañado o un cable que no es de 50 ohmios |
| Nada | ROE alta. En la carta de Smith, un arco o círculos cerca del borde exterior. | Si la curva entra en espiral hacia el centro, el cable tiene muchas pérdidas |
| Mueva cada conector | La curva no se mueve | Un mal conector. Rehágalo. |

### Encontrar la longitud, o una rotura, con cualquier firmware

Funciona porque un cable abierto parece un corto a una frecuencia exacta.

1. Calibre en el puerto 1. Empiece en la frecuencia más baja del analizador, o en 1 MHz.
2. Conecte el cable con el extremo lejano **abierto**.
3. Ponga FORMAT en SMITH. En STATIO VNA está en ANALIZADOR, FORMATO.
4. Desde la frecuencia más baja, busque el **primer** punto en que la curva llega al extremo **izquierdo** de la carta. Ahí la resistencia y la reactancia están las dos cerca de cero.
5. Lea esa frecuencia con un marcador.

**Longitud en metros = 75 x factor de velocidad / frecuencia en MHz**

**Longitud en pies = 246 x factor de velocidad / frecuencia en MHz**

**Ejemplo.** Un cable RG-58, factor de velocidad 0.66, llega por primera vez al lado izquierdo en 2.70 MHz. 75 x 0.66 / 2.70 = 18.3 metros. Si sabe que el cable mide 30 metros, está roto hacia los 18.

> **Solo como referencia.** Son valores típicos. El valor real es el que da el fabricante del cable para el número de pieza exacto impreso en la cubierta. Los cables vendidos con el mismo nombre pueden variar, sobre todo el RG-8X.

| Cable | Factor de velocidad |
|---|---|
| RG-58, RG-213, dieléctrico sólido | 0.66 |
| RG-316 | 0.695 |
| RG-8X | 0.78 |
| LMR-240 | 0.84 |
| LMR-400 | 0.85 |
| 1/2 Heliax | 0.88 |

### Encontrar la falla con STATIO VNA

CABLE muestra la distancia en la parte de abajo y dibuja un pico en cada falla.

![Encontrar la falla con STATIO VNA](images/manual/callout-cable.png)

*La marca 6 es una mala unión a 7.4 metros. La marca 7 es el extremo lejano abierto. Un cable bueno solo muestra el extremo lejano.*

### Medir la pérdida

1. Deje el extremo lejano abierto, o en corto.
2. **Fábrica:** FORMAT, LOGMAG en S11. Lea los dB en su frecuencia y **divídalos entre dos**. La señal bajó por el cable y volvió, así que perdió dos veces.
3. **STATIO VNA:** CABLE, VISTA, PÉRDIDA. Ya está dividido.

**Ejemplo.** S11 marca -2.2 dB en 14 MHz. La pérdida es de 1.1 dB.

Pérdida típica de un cable en buen estado, 30 metros (100 pies) a 14 MHz:

| Cable | Aprox. |
|---|---|
| RG-316 | 3 dB |
| RG-58 | 1.7 dB |
| RG-8X | 1.2 dB |
| LMR-240 | 0.9 dB |
| RG-213 | 0.8 dB |
| LMR-400 | 0.5 dB |

*Cifras aproximadas para orientarse. Use la hoja de datos del fabricante para aceptar o rechazar un cable. La pérdida es mayor a frecuencias más altas.*

Si lee mucho más que esto, el cable está mojado, viejo o no es lo que dice la etiqueta.

## 9. Tarea: probar una carga ficticia

1. Calibre en el rango en que la va a usar.
2. Conecte la carga ficticia al puerto 1.

| Debe ver | Si no |
|---|---|
| Una línea plana, ROE por debajo de 1.2 en HF | Un valle o una pendiente significa que la carga no es buena a esa frecuencia |
| A menudo sube despacio en VHF y UHF | Normal. Use la carga solo donde se mantenga baja. |
| STATIO dice RESPUESTA PLANA cuando la ROE está cerca de 1 | Correcto para una carga ficticia |

Deje enfriar la carga ficticia antes de conectarla.

## 10. Tarea: probar un filtro

1. Ponga un rango que cubra el filtro, con espacio a ambos lados.
2. Calibre con el paso pasante.
3. Una los dos cables directamente.
4. Ponga el filtro entre ellos.

| Paso | Firmware de fábrica | STATIO VNA |
|---|---|---|
| Ver S21 | CHANNEL, S21 THROUGH. FORMAT, LOGMAG. | PRUEBA DE FILTRO en Inicio, luego INICIO MHZ y FIN MHZ. Nombra el filtro y da sus bordes. O bien ANALIZADOR, MEDIDA. |

| Cuándo | Debe ver |
|---|---|
| Cables unidos entre sí | Una línea plana en 0 dB |
| Filtro en su sitio | Cerca de 0 dB donde debe dejar pasar, y muy abajo donde debe bloquear |

![Tarea: probar un filtro](images/manual/na-s21.png)

*Un filtro pasabanda de 2 metros en STATIO VNA. La parte alta es plana y está cerca de 0 dB, y los lados caen.*

La lectura más profunda que obtiene sin nada entre los puertos es lo más bajo que puede ver el analizador. Un filtro que bloquee más que eso no lo mostrará.

**Nunca conecte un transmisor ni la salida de un amplificador directamente al puerto 2.**

## 11. Cuando algo se ve mal

Empiece por arriba. Pare en el primero que lo arregle.

1. **¿Está congelado?** Fábrica: mire PAUSE SWEEP. STATIO: busque PAUSA.
2. **¿Está calibrado para este rango?** Fábrica: una C mayúscula y un número a la izquierda. STATIO: CAL arriba.
3. **¿La carga lee cerca de 1?** Póngala y mire. Si no, calibre otra vez.
4. **¿Están apretados todos los conectores?** Mire la curva mientras mueve cada uno.
5. **¿Es el rango correcto?** El mínimo puede estar fuera de la pantalla. Haga un barrido más ancho.
6. **¿Es el cable?** Conecte la antena con otro.
7. **¿Hay un transmisor cerca?** Las emisoras de radiodifusión y otras radios entran en una antena grande y hacen saltar la curva.

| Ve | Lo más probable |
|---|---|
| La curva se mueve al tocar el coaxial | Corriente por el exterior del coaxial. Añada un choque en el punto de alimentación. |
| La curva tiene picos o salta | Una señal fuerte cerca, o un conector flojo |
| La curva se vuelve irregular en UHF | Normal. Cuanto más arriba, menos señal tiene el analizador. |
| Los dos firmwares difieren un poco entre 810 y 900 MHz | Es lo esperado. Pasan a una señal más débil en puntos distintos. |
| Pérdida de retorno por encima de 0 dB, o una ROE sin sentido | La calibración está mal o es de otro rango |
| En la pantalla de fábrica cambia la línea equivocada | Está activa otra curva |

## 12. Registro de la antena

Tome lecturas cuando la antena sea nueva y funcione. La próxima vez que falle, sabrá qué cambió. Imprima esta página.

| | |
|---|---|
| Estación o lugar | |
| Antena | |
| Altura y dirección | |
| Tipo y longitud de la línea | |
| Fecha y tiempo atmosférico | |
| Medido en (lado de la radio o punto de alimentación) | |

| Banda | Mínimo, MHz | ROE en el mínimo | ROE, borde bajo | ROE, borde alto | Archivo |
|---|---|---|---|---|---|
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |

| Línea | Lectura |
|---|---|
| Longitud medida | |
| Pérdida, y a qué frecuencia | |
| Fallas, y a qué distancia | |

<div class="card">

## 13. Tarjeta de bolsillo

**1. Seguridad.** Radio desconectada. Sin estática. Sin tormentas.

**2. Calibre.** Ponga el rango. Abierto, corto, carga, en el extremo del latiguillo.

**3. Compruébelo.**

| En el puerto | ROE | Punto de Smith |
|---|---|---|
| Carga | Cerca de 1 | Centro |
| Abierto | Se sale por arriba | Derecha |
| Corto | Se sale por arriba | Izquierda |

**4. Mida.**

| Ve | Significa |
|---|---|
| Mínimo a frecuencia demasiado baja | Demasiado larga |
| Mínimo a frecuencia demasiado alta | Demasiado corta |
| En su sitio, poco profundo | Alimentación, balun o radiales |
| Alta en todas partes | Rotura, corto o banda equivocada |
| Baja en todas partes | Carga ficticia o línea con pérdidas |

**5. Números.** ROE 1.5 es buena. 2.0 es utilizable. 3.0 necesita un acoplador.

**Cable, extremo lejano abierto:** longitud en metros = 75 x factor de velocidad / primeros MHz en el lado izquierdo de la carta de Smith. Pérdida = la mitad de S11 en dB.

**¿Está calibrado?** Fábrica: C y un número a la izquierda. STATIO: CAL arriba.

</div>

---

Escrita para los dueños del DeepVNA 101 por Anthony "K4DIA" Pelfanio. El DeepVNA 101 lo fabrica DeepElec. Este no es un documento de DeepElec.
