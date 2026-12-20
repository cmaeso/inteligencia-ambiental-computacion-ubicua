# Guion de la exposición

**Presupuesto: 10 minutos.** Diapositivas 7:02, vídeo 2:03, margen 0:55.

Diez diapositivas contadas **como una historia**. El hilo es este:

> Tenemos un problema → y cuesta dinero de verdad → lo que existe no lo resuelve → **por eso** esta estructura → y no para una piscina, sino para cualquiera → así se comporta → así funciona → así falla → y así lo cuenta.

Cada diapositiva termina empujando a la siguiente. **Esas frases de enlace no os las saltéis**: son lo que hace que suene a historia y no a lista.

**Reparto: un solo cambio de voz, en medio.**

| Voz | Diapositivas | Bloque |
|---|---|---|
| **Carmen** | 1 – 6 | Problema, contexto, estado del arte, estructura y objetivo |
| **Miriam** | 7 – 10 | Comportamiento, demostración y vídeo, fallos y comunicaciones |

El relevo es entre la **6** y la **7**, y lo abre **Miriam** con la frase de enlace. Si la dice Carmen y luego entra Miriam, el corte se nota; diciéndola Miriam, suena a que recoge el hilo.

**Al grabar:** una diapositiva por toma, con un segundo de silencio al principio y al final para cortar limpio.

---

## 1 · Portada · 0:12 · Carmen

> Somos Carmen Maeso y Miriam Kilani. Os traemos un sistema que mantiene solo el nivel de agua de una piscina y, sobre todo, que lleva la cuenta de lo que gasta.

*(«sobre todo» ya anuncia de qué va la historia: de medir)*

---

## 2 · Nuestro problema · 0:45 · Carmen

> La piscina se rellena a mano. Se abre el grifo, se calcula a ojo cuánto tiempo hace falta y hay que acordarse de volver a cerrarlo.
>
> Ese cálculo falla hacia los dos lados. A veces se olvida y la piscina se desborda. Y el resto del tiempo el nivel está por debajo del que debería, que no es un problema estético: el skimmer es la boca por la que la depuradora aspira el agua, y si el nivel baja de ahí, la bomba traga aire y se puede dañar.
>
> Pero el que más nos interesa es el tercero, porque no se ve: **nadie sabe cuánta agua se ha ido**. No se puede saber si se gasta de más, ni si hay una fuga, ni si algo mejora.

**→ Empuja a la 3:**
> Y eso, en dinero, es bastante más de lo que parece.

---

## 3 · Contexto: cuánto cuesta ese olvido · 0:50 · Carmen

> El agua no tiene un precio único: se factura **por tramos crecientes**. Y una vivienda con piscina ya consume en la parte alta de la tarifa, así que el agua que se desperdicia no se paga al precio medio, sino **al más caro del recibo**: hasta cinco euros con ochenta el metro cúbico.
>
> Con eso, olvidar la toma abierta una noche —ocho horas a doce litros por minuto— son casi seis metros cúbicos. **Unos treinta y cuatro euros de una sentada.** Y el efecto no acaba ahí, porque ese consumo empuja el resto del mes hacia tramos superiores y encarece también el agua que sí se ha usado.
>
> En la piscina de Madrid es todavía peor: el Canal de Isabel II aplica un recargo estacional del cincuenta por ciento, justo en los meses en que hay que llenar.
>
> Enfrente, el sistema completo cuesta unos cuarenta y cinco euros, y gasta menos de un vatio. **Evitando dos olvidos, se paga en su primer verano.**

*(Todas las cifras están citadas en la memoria: tarifas de GALASA en el BOJA, tarifas 2026 del Canal de Isabel II y datos del INE.)*

**→ Empuja a la 4:**
> Así que merece la pena resolverlo. Lo siguiente que miramos fue si ya estaba resuelto.

---

## 4 · Y lo que ya existe · 0:45 · Carmen

> Y lo está, en parte.
>
> El regulador mecánico de skimmer cuesta entre veinte y ochenta euros y mantiene el nivel perfectamente. Pero para funcionar exige dejar la toma de agua abierta de forma permanente: no elimina el riesgo de inundación, lo traslada a un flotador de plástico.
>
> El electrónico sí cierra el paso, pero se va de trescientos cincuenta a setecientos cuarenta y cinco euros.
>
> Y luego está el conectado, que avisa al móvil y da el consumo. Es **el más caro de los tres**: en catálogo arranca en setecientos veintiún euros. Y aun así **no mide**: su propia ficha dice que *estima* el consumo, porque lo calcula multiplicando el tiempo que la válvula ha estado abierta.
>
> Y si lo que queremos es detectar fugas, una estimación no sirve: una fuga se detecta comparando el consumo **real** con el esperado.

**→ Empuja a la 5:**
> Ninguno nos vale. Y de lo que le falta a cada uno salen, una a una, nuestras decisiones de diseño.

---

## 5 · Por eso esta estructura · 0:45 · Carmen

> Tres decisiones, y cada una responde a un fallo de la diapositiva anterior.
>
> La primera: **separar disparar de medir**. El flotador solo dice si se ha cruzado un umbral; quien cuenta los litros es el caudalímetro. Así medimos de verdad, que era lo que no hacía ninguno.
>
> La segunda: la válvula es **normalmente cerrada**, justo lo contrario del regulador mecánico. Aquí el estado por defecto, sin corriente, es cerrado.
>
> Y la tercera: toda la lógica vive en el microcontrolador, no en la nube. Si se cae la red, el sistema pierde el registro, pero sigue manteniendo el nivel.
>
> Un apunte: el relé no es el actuador. Es la interfaz de potencia que aísla el circuito de control, a tres voltios, del de la válvula, a doce.

**→ Empuja a la 6:**
> Pero esto todavía es el esquema de **una** instalación. Y nosotras teníamos dos piscinas.

---

## 6 · Objetivo: que valga para cualquier piscina · 0:50 · Carmen

> Y ahí está el objetivo real del proyecto. Teníamos dos piscinas distintas, una en Almería y otra en Madrid, y eso en vez de ser un estorbo se convirtió en el requisito: lo que entregamos no es una instalación concreta, es un prototipo que se adapta.
>
> Y se adapta por tres vías.
>
> La primera, **dónde va el sensor**. El flotador no va en la piscina, va dentro del skimmer. Como es una cámara comunicada, marca el mismo nivel que el vaso pero con el agua en reposo; lo tiene cualquier piscina; y la tapa se levanta a mano, así que no hace falta obra ni queda nada dentro del agua.
>
> La segunda, **la configuración está fuera del código**. Ningún usuario debería tener que tocar un programa, así que los tiempos, los umbrales y los litros por pulso están en un archivo de texto que se edita aparte.
>
> Y la tercera es consecuencia de las otras dos: por eso un banco de pruebas es suficiente. Lo que cambia de una piscina a otra son **los valores de ese archivo, no el programa**.

*(Carmen termina aquí. **No digas la frase de enlace**: la dice Miriam al empezar la 7.)*

---

## 7 · Lo difícil no es abrir el agua · 0:45 · Miriam

**Entra Miriam.** Empieza recogiendo el hilo de Carmen:

> Y con eso montado, lo difícil ya no es la instalación: es decidir **cuándo** abrir.
>
> Porque abrir una válvula es trivial. El problema es que un flotador **no distingue entre que falte agua y que el agua se mueva**. Si alguien se baña, el sensor avisa igual.
>
> Por eso filtramos a tres escalas, y están encadenadas. El skimmer quita el oleaje, porque el agua de dentro está en reposo. El antirrebote, en milisegundos, quita la vibración del contacto. Y la ventana de confirmación, en minutos, quita los falsos avisos: si la señal no se mantiene durante toda la ventana, se descarta el intento entero.
>
> Y fijaos en la línea de abajo: **cierra por nivel, no por tiempo**. El llenado termina cuando el sensor dice que el nivel está bien. El tiempo solo sirve para detectar que algo va mal.

**→ Empuja a la 8:**
> Y esto no es teoría, lo hemos probado.

---

## 8 · La demostración · 0:35 + vídeo · Miriam

> Estas dos trazas son de sesiones reales.
>
> A la izquierda, un llenado normal. Fijaos en el orden: primero el sensor dice que el nivel es correcto e **inmediatamente después** aparece el llenado terminado. Cerró por nivel, no por tiempo.
>
> A la derecha, el caso que ningún regulador comercial distingue: el sistema entra en confirmando, la señal no se mantiene y vuelve a reposo **descartado**, sin haber tocado el relé.
>
> Y ahora os lo enseñamos montado y funcionando con agua.

**[ VÍDEO DE LA DEMOSTRACIÓN · 2:03 ]**

---

## 9 · Comportamiento ante fallos · 0:45 · Miriam

> Un sistema que mete agua sin que nadie lo vigile tiene que fallar hacia el lado seguro, así que esta es para nosotras la diapositiva más importante.
>
> Si se va la luz, la válvula es normalmente cerrada y el agua se corta sola. Al arrancar, la salida se pone en reposo antes que nada. Si el grifo está cerrado, el caudalímetro no detecta paso de agua y el sistema se bloquea. Si el nivel no sube, corta por tiempo. Y si los llenados se repiten sin resolver nada, también.
>
> Son barreras **independientes**: cada una actúa aunque fallen las demás, y la primera ni siquiera depende de que el software funcione.
>
> Y lo de abajo es deliberado: **bloqueado no reintenta solo**. Insistir ante una avería solo gastaría más agua, así que se para y avisa. Ningún regulador comercial de los que miramos sabe que está fallando.

**→ Empuja a la 10:**
> Y avisar, claro, implica que alguien lo esté escuchando.

---

## 10 · Comunicaciones · 0:50 · Miriam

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
| Carmen | Problema y contexto económico | 1 – 3 | 1:47 |
| Carmen | Estado del arte, estructura y objetivo | 4 – 6 | 2:20 |
| | **Carmen habla** | **1 – 6** | **4:07** |
| Miriam | Comportamiento | 7 | 0:45 |
| Miriam | Demostración | 8 | 0:35 |
| Miriam | Vídeo | — | 2:03 |
| Miriam | Fallos | 9 | 0:45 |
| Miriam | Comunicaciones y cierre | 10 | 0:50 |
| | **Miriam habla** | **7 – 10** | **2:55** |
| | **Total** | | **9:05** |

Sobra **0:55**. Es margen a propósito: en directo siempre se va más lento.

Hablando son 4:07 y 2:55, porque los dos minutos de vídeo caen dentro de la parte de Miriam. Está repartido.

---

## Si os pasáis de tiempo

Por orden, lo que recortaría:

1. En la **3**, el recargo de Madrid. Quince segundos, y el argumento aguanta sin él.
2. En la **5**, el apunte del relé. Quince segundos.
3. En la **4**, la mención al producto conectado. Quince segundos. *(Pero entonces en la 10 no digáis «cerramos el círculo», porque el círculo lo abre esa frase.)*
4. En la **10**, lo de nRF Connect. Diez segundos.

Lo último que quitaría, pase lo que pase, es la **9** y las frases de enlace entre diapositivas.

---

## Preguntas que pueden caer

### Por la electroválvula

> Es servoasistida: el solenoide solo abre un pilotaje, y quien mueve la membrana es la propia presión del agua. Eso significa que **necesita presión para cerrar**, no solo para abrir: tiene un mínimo de 0,2 bar y un sentido de flujo obligatorio, y eso descarta alimentarla por gravedad. La red doméstica está de sobra dentro de su rango. Fue un requisito que no habíamos documentado y que nos apareció al montar: ahora está recogido como requisito de instalación.

### Por los litros de la traza

**Esta es la que más cuidado requiere.** En el vídeo se ve un llenado de diez segundos con 0,31 litros, que son menos de dos litros por minuto. Para un grifo abierto es poco, y alguien lo puede notar.

> La constante de pulsos por litro es todavía **la del fabricante, sin calibrar**. Eso significa que ahora mismo la medida es consistente pero no exacta: sirve para comparar llenados entre sí, no para dar un valor absoluto. La calibración es inmediata, llenando un volumen conocido y contando pulsos.

**Si podéis, calibradlo antes del martes** y así la respuesta sobra. Son cinco minutos: una jarra de un litro, contáis los pulsos y ajustáis `PULSOS_POR_LITRO`. Pedídmelo y os digo exactamente cómo.

### Por qué un banco de pruebas y no la piscina

> Porque son dos piscinas distintas y en diciembre están fuera de servicio. Y porque lo que cambia de una instalación a otra son los valores del archivo de configuración, no el programa: el banco valida lo mismo.

### Si sale el tema de la manguera

Carmen reventó el flexo de la ducha probando el sistema. Si surge, es buen material:

> Probando con un flexo de ducha se nos soltó el trenzado: no está hecho para aguantar presión retenida durante horas. En una instalación real la válvula va sobre tubería fija, que sí lo está. Nos sirvió para ver que **dónde se monta la válvula importa tanto como la válvula**.

No lo saquéis vosotras, pero si alguien pregunta por la fiabilidad del montaje, ahí lo tenéis.
