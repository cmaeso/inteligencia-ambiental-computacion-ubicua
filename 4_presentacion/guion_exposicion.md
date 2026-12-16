# Guion de la exposición

**Presupuesto: 10 minutos.** Diapositivas 6:50, vídeo 2:00, margen 1:10.

Nueve diapositivas contadas **como una historia**. El hilo es este:

> Tenemos un problema → lo que existe no lo resuelve → **por eso** esta estructura → y no para una piscina, sino para cualquiera → así se comporta → así funciona → así falla → y así lo cuenta.

Cada diapositiva termina empujando a la siguiente. **Esa frase final no os la saltéis**, es lo que hace que suene a historia y no a lista.

**Reparto: un solo cambio de voz, en medio.**

| Voz | Diapositivas | Bloque |
|---|---|---|
| **Carmen** | 1 – 5 | Portada, problema, estado del arte, estructura y objetivo |
| **Miriam** | 6 – 9 | Comportamiento, demostración y vídeo, fallos y comunicaciones |

El relevo es entre la **5** y la **6**, y lo abre **Miriam** con la frase de enlace. Si la dice Carmen y luego entra Miriam, el corte se nota; diciéndola Miriam, suena a que recoge el hilo.

**Al grabar:** una diapositiva por toma, con un segundo de silencio al principio y al final para cortar limpio.

---

## 1 · Portada · 0:12

> Somos Carmen Maeso y Miriam Kilani. Os traemos un sistema que mantiene solo el nivel de agua de una piscina y, sobre todo, que lleva la cuenta de lo que gasta.

*(«sobre todo» ya anuncia de qué va la historia: de medir)*

---

## 2 · Nuestro problema · 0:55

> La piscina se rellena a mano. Se abre el grifo, se calcula a ojo cuánto tiempo hace falta y hay que acordarse de volver a cerrarlo.
>
> Ese cálculo falla hacia los dos lados. A veces se olvida y la piscina se desborda. Y el resto del tiempo el nivel está por debajo del que debería, que no es un problema estético: el skimmer es la boca por la que la depuradora aspira el agua, y si el nivel baja de ahí, la bomba traga aire y se puede dañar.
>
> Pero el problema que más nos interesa es el tercero, porque no se ve: **nadie sabe cuánta agua se ha ido**. No se puede saber si se gasta de más, ni si hay una fuga, ni si algo mejora.
>
> Y añadimos dos condiciones que lo marcan todo: son dos piscinas distintas, una en Almería y otra en Madrid, y sus dueños no quieren manejar nada.

**→ Empuja a la 3:**
> Así que lo primero que hicimos fue mirar si esto ya estaba resuelto.

---

## 3 · Lo que ya existe · 0:50

> Y lo está, en parte.
>
> El regulador mecánico de skimmer cuesta entre veinte y ochenta euros y mantiene el nivel perfectamente. Pero para funcionar exige dejar la toma de agua abierta de forma permanente: no elimina el riesgo de inundación, lo traslada a un flotador de plástico.
>
> El electrónico sí cierra el paso, pero se va de trescientos ochenta a setecientos cuarenta y cinco euros.
>
> Y hay alguno conectado, que avisa al móvil y calcula el consumo. Pero lo calcula multiplicando el tiempo que la válvula ha estado abierta. Eso es **estimar**, no medir. Y si lo que queremos después es detectar fugas, una estimación no sirve: una fuga se detecta comparando el consumo **real** con el esperado.

**→ Empuja a la 4:**
> Ninguno nos vale. Y de lo que le falta a cada uno salen, una a una, nuestras decisiones de diseño.

---

## 4 · Por eso esta estructura · 0:50

> Tres decisiones, y cada una responde a un fallo de la diapositiva anterior.
>
> La primera: **separar disparar de medir**. El flotador solo dice si se ha cruzado un umbral; quien cuenta los litros es el caudalímetro. Así medimos de verdad, que era lo que no hacía ninguno.
>
> La segunda: la válvula es **normalmente cerrada**, justo lo contrario del regulador mecánico. Aquí el estado por defecto, sin corriente, es cerrado.
>
> Y la tercera: toda la lógica vive en el microcontrolador, no en la nube. Si se cae la red, el sistema pierde el registro, pero sigue manteniendo el nivel.
>
> Un apunte: el relé no es el actuador. Es la interfaz de potencia que aísla el circuito de control, a tres voltios, del de la válvula, a doce.

**→ Empuja a la 5:**
> Pero esto todavía es el esquema de **una** instalación. Y nosotras teníamos dos piscinas.

---

## 5 · Objetivo: que valga para cualquier piscina · 0:55

> Y ahí está el objetivo real del proyecto. Tener dos piscinas distintas, en vez de ser un estorbo, se convirtió en el requisito: lo que entregamos no es una instalación concreta, es un prototipo que se adapta.
>
> Y se adapta por tres vías.
>
> La primera, **dónde va el sensor**. El flotador no va en la piscina, va dentro del skimmer. Como es una cámara comunicada, marca el mismo nivel que el vaso pero con el agua en reposo; lo tiene cualquier piscina; y la tapa se levanta a mano, así que no hace falta obra ni queda nada dentro del agua.
>
> La segunda, **la configuración está fuera del código**. Ningún usuario debería tener que tocar un programa, así que los tiempos, los umbrales y los litros por pulso están en un archivo de texto que se edita aparte.
>
> Y la tercera es consecuencia de las otras dos: por eso un banco de pruebas es suficiente. Lo que cambia de una piscina a otra son **los valores de ese archivo, no el programa**.

*(Carmen termina aquí. **No digas la frase de enlace**: la dice Miriam al empezar la 6.)*

---

## 6 · Lo difícil no es abrir el agua · 0:50

**Entra Miriam.** Empieza recogiendo el hilo de Carmen:

> Y con eso montado, lo difícil ya no es la instalación: es decidir **cuándo** abrir.
>
> Porque abrir una válvula es trivial. El problema es que un flotador **no distingue entre que falte agua y que el agua se mueva**. Si alguien se baña, el sensor avisa igual.
>
> Por eso filtramos a tres escalas, y están encadenadas. El skimmer quita el oleaje, porque el agua de dentro está en reposo. El antirrebote, en milisegundos, quita la vibración del contacto. Y la ventana de confirmación, en minutos, quita los falsos avisos: si la señal no se mantiene durante toda la ventana, se descarta el intento entero.
>
> Lo bonito es que la ventana nunca llega a ver la señal sucia, porque el antirrebote ya la ha limpiado antes.
>
> Y fijaos en la línea de abajo: **cierra por nivel, no por tiempo**. El llenado termina cuando el sensor dice que el nivel está bien. El tiempo solo sirve para detectar que algo va mal.

**→ Empuja a la 7:**
> Y esto no es teoría, lo hemos probado.

---

## 7 · La demostración · 0:35 + vídeo

> Esta traza es de una sesión real.
>
> A la izquierda, un llenado normal. Fijaos en el orden: primero el sensor dice que el nivel es correcto e **inmediatamente después** aparece el llenado terminado. Cerró por nivel.
>
> A la derecha está lo que más nos importa, porque es justo el caso que ningún regulador comercial distingue: el sistema entra en confirmando, la señal se interrumpe antes de que pase la ventana y vuelve a reposo descartado. **Sin haber tocado el relé.**
>
> Os lo enseñamos funcionando.

**[ VÍDEO DE LA DEMOSTRACIÓN · 2:00 ]**

---

## 8 · Comportamiento ante fallos · 0:45

> Un sistema que mete agua sin que nadie lo vigile tiene que fallar hacia el lado seguro, así que esta es para nosotras la diapositiva más importante.
>
> Si se va la luz, la válvula es normalmente cerrada y el agua se corta sola. Al arrancar, la salida se pone en reposo antes que nada. Si el grifo está cerrado, el caudalímetro no detecta paso de agua y el sistema se bloquea. Si el nivel no sube, corta por tiempo. Y si los llenados se repiten sin resolver nada, también.
>
> Son barreras **independientes**: cada una actúa aunque fallen las demás, y la primera ni siquiera depende de que el software funcione.
>
> Y lo de abajo es deliberado: **bloqueado no reintenta solo**. Insistir ante una avería solo gastaría más agua, así que se para y avisa. Ningún regulador comercial de los que miramos sabe que está fallando.

**→ Empuja a la 9:**
> Y avisar, claro, implica que alguien lo esté escuchando.

---

## 9 · Comunicaciones · 0:55

> El microcontrolador tiene Bluetooth, y usamos el servicio UART de Nordic, que es un perfil estándar. El nodo se anuncia como «Piscina» y publica líneas de texto: cada cambio de estado, los litros de cada llenado, el motivo cuando se bloquea, y un latido para saber que sigue vivo.
>
> Que sean líneas de texto plano no es casualidad: es lo que permite que cualquier cliente las entienda sin saber nada del proyecto. Lo validamos primero con nRF Connect, que es una aplicación genérica de Bluetooth, y después escribimos nuestro propio panel con Web Bluetooth **sin cambiar una línea del firmware**.
>
> Desde fuera se puede consultar el estado y levantar un bloqueo, pero **no existe ningún comando que abra la válvula**. Es una decisión de seguridad: la única forma de que entre agua es que el nodo lo decida con su propio sensor.
>
> Y así cerramos el círculo. El siguiente paso es una pasarela que guarde el histórico y avise de anomalías, que es la base del detector de fugas de la práctica dos. Porque medir el caudal real no era un capricho: es lo único que permite comparar lo que se gasta con lo que se debería gastar.
>
> Y ahí es donde aparecen las fugas. Muchas gracias.

---

## Tiempos

| Voz | Bloque | Diapositivas | Tiempo |
|---|---|---|---|
| Carmen | Problema y estado del arte | 1 – 3 | 1:57 |
| Carmen | Estructura y objetivo | 4 – 5 | 1:45 |
| | **Carmen habla** | **1 – 5** | **3:42** |
| Miriam | Comportamiento | 6 | 0:50 |
| Miriam | Demostración | 7 | 0:35 |
| Miriam | Vídeo | — | 2:00 |
| Miriam | Fallos | 8 | 0:45 |
| Miriam | Comunicaciones y cierre | 9 | 0:55 |
| | **Miriam habla** | **6 – 9** | **5:05** |
| | **Total** | | **8:47** |

Sobra **1:13**. Es margen a propósito: en directo siempre se va más lento.

Miriam lleva dos minutos de vídeo dentro de su parte, así que **hablando** son 3:42 y 3:05. Está repartido.

---

## Si aun así os pasáis

Por orden, lo que recortaría:

1. En la **4**, el apunte del relé. Quince segundos.
2. En la **3**, la mención al producto conectado, dejando solo mecánico contra electrónico. Quince segundos. *(Pero entonces en la 9 no digáis «cerramos el círculo», porque el círculo lo abre esa frase.)*
3. En la **9**, lo de nRF Connect. Diez segundos.

Lo último que quitaría, pase lo que pase, es la **8** y las frases de enlace entre diapositivas.
