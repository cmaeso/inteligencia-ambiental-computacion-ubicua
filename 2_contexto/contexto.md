# Contexto del proyecto

**Automatización del llenado de una piscina doméstica: control de nivel y registro de consumo**

---

## 1. Problema

El mantenimiento del nivel del agua de la piscina de una vivienda familiar se realiza de forma completamente manual. Durante el verano, la evaporación hace que el nivel del agua baje con rapidez, de forma que es necesario reponer agua cada pocos días. Actualmente, dicho procedimiento se realiza abriendo una manguera y cerrándola un rato después, calculando a ojo el tiempo necesario.

Este método falla con frecuencia debido al error humano al calcular o al estar pendiente del tiempo, siendo habitual que la piscina se desborde y se desperdicie una gran cantidad de agua. Por tanto, el problema es doble: aumenta el coste de agua innecesariamente y el nivel de la piscina no queda en el rango adecuado para su correcto funcionamiento.

Además, no se lleva a cabo ningún registro del agua consumida, lo cual sería útil para identificar posibles fugas.

---

## 2. Contexto operativo

El sistema se desarrolla sobre **dos piscinas distintas**, situadas en Almería y en Madrid. Trabajar sobre dos instalaciones diferentes es una decisión deliberada: obliga a que la solución no quede ajustada a las particularidades de una piscina concreta y a que el procedimiento de instalación sea reproducible.

### 2.1. Piscina de Almería

Se encuentra en una vivienda unifamiliar en Vera, provincia de Almería. Se trata de una piscina de obra con gresite, enterrada, con unas dimensiones aproximadas de 6 × 3 × 1,8 m en la parte más profunda. Carece de cubierta.

El llenado se realiza desde un grifo exterior mediante una manguera.

Los usuarios del sistema son adultos de entre 60 y 70 años. Actualmente son ellos quienes se encargan del mantenimiento íntegro de la piscina: limpieza, tratamiento y llenado del agua. Por ello resulta fundamental diseñar un sistema sencillo, que puedan utilizar y que no exija configuración.

### 2.2. Piscina de Madrid

> **[PENDIENTE]** Faltan los datos equivalentes: tipo de piscina y dimensiones, si tiene cubierta y quién se encarga del mantenimiento.
>
> El dato relevante que sí se conoce es que **el llenado no se realiza con manguera, sino desde una toma fija con tubería**. La intervención es por tanto más compleja que en el caso anterior, pero el punto de corte es el mismo: una electroválvula instalada antes de la entrada de agua.

### 2.3. Punto de instalación: el skimmer

El sensor de nivel no se instala en el vaso de la piscina, sino dentro del **skimmer**: la arqueta registrable situada en el borde, por la que la bomba de la depuradora aspira el agua de la superficie.

Esta ubicación resuelve varios problemas a la vez, sin coste añadido:

- **Mide el mismo nivel.** El skimmer es una cámara comunicada con la piscina, de modo que el agua de su interior está siempre a la misma altura que la del vaso.
- **El agua está en reposo.** La comunicación con la piscina es estrecha y la cámara está cerrada, por lo que el oleaje provocado por los bañistas o por el viento queda amortiguado antes de llegar al sensor. Es un filtro físico que no requiere ni electrónica ni código.
- **No exige obra.** La tapa es registrable y se levanta a mano, de modo que tanto la instalación del flotador como el paso del cable se resuelven sin modificar la estructura de la piscina.
- **No invade el vaso.** El sensor queda fuera del alcance de los bañistas y no hay ningún elemento visible ni ningún soporte sobre la lámina de agua.
- **Es común a las dos instalaciones.** Ambas piscinas disponen de skimmer, por lo que el procedimiento de montaje es el mismo con independencia del tipo de piscina y del sistema de llenado.

Además, el skimmer es precisamente el punto en el que el nivel resulta crítico: si el agua baja por debajo de su boca, la bomba aspira aire y puede dañarse. Medir ahí es medir donde el problema se manifiesta.

Como limitación, el cesto recogehojas del propio skimmer obliga a situar el flotador de forma que no interfiera ni con el cesto ni con la aspiración. El cesto actúa, de hecho, como protección adicional: retiene las hojas y la suciedad antes de que alcancen el sensor.

---

## 3. Cuantificación del problema

### 3.1. Cuánta agua se pierde

La lámina de agua de la piscina de Vera mide 6 × 3 m, es decir, **18 m²**. Cada milímetro que baja el nivel equivale a 18 litros.

En verano, en el sureste peninsular, una piscina descubierta pierde del orden de **5 mm diarios** por evaporación. Sobre esta superficie son unos **90 litros al día**, y a lo largo de la temporada de baño, de junio a septiembre, alrededor de **11 m³**.

Esta cifra es una estimación de orden de magnitud: depende de la temperatura, la humedad y sobre todo del viento, y no se dispone de una medida tomada en esta piscina. Precisamente por eso el sistema propuesto incorpora un caudalímetro, que sustituirá la estimación por una medida real.

Conviene distinguir dos conceptos que se confunden con facilidad:

- **La evaporación es consumo legítimo.** Hay que reponerla, y el sistema no la evita; lo que hace es reponerla con precisión en lugar de a ojo.
- **El desbordamiento es desperdicio puro.** Es agua ya pagada que se tira por el rebosadero, y es lo que el sistema elimina.

### 3.2. Cuánto cuesta realmente ese agua

El agua no se factura a un precio único, sino **por tramos de consumo crecientes**, y el recibo no contiene un solo concepto sino cuatro.

El abastecimiento en la comarca lo gestiona GALASA, con las siguientes tarifas para uso doméstico en la zona de Levante (Resolución de 19 de julio de 2024, BOJA n.º 149):

| Tramo de consumo | Abastecimiento |
|---|---|
| Hasta 10 m³ por vivienda y mes | 0,99 €/m³ |
| Más de 10 y hasta 15 m³ | 2,49 €/m³ |
| Más de 15 m³ | 3,74 €/m³ |

A esta cifra hay que sumarle, sobre el mismo metro cúbico:

- **Alcantarillado y depuración**, que se facturan aparte y suponen en Andalucía unos 0,79 €/m³ de media.
- **El canon de mejora autonómico**, que en el tramo alto es de 0,78 €/m³ (Ley 9/2010, de Aguas de Andalucía, en la redacción vigente para 2025).
- **El IVA**, que grava el conjunto.

Sumando los cuatro conceptos, **el metro cúbico consumido en el tramo alto se acerca a los 5,80 €**, frente a poco más de 1 € en el primer tramo. El precio marginal del agua se multiplica por cinco a medida que sube el consumo.

Como referencia comparativa, el coste unitario medio del agua en 2024 fue de 2,02 €/m³ en el conjunto de España, 1,86 €/m³ en Andalucía y 1,74 €/m³ en la Comunidad de Madrid (INE, 2026). Son promedios sobre todos los tramos, y por eso quedan muy por debajo del precio que paga realmente una vivienda con piscina.

### 3.3. El coste de un desbordamiento

La consecuencia de este sistema de tramos es que **el agua desperdiciada no se paga al precio medio, sino al del tramo más caro**: una vivienda con piscina ya está consumiendo en la parte alta de la tarifa, de modo que cada litro que se tira es de los más caros del recibo.

Olvidar la manguera abierta una noche —unas ocho horas a 12 litros por minuto— son **5,8 m³**, que a precio de tramo alto suponen alrededor de **34 €** en un solo episodio. Y el efecto no se detiene ahí: ese consumo empuja el resto del mes hacia tramos superiores, encareciendo también el agua que sí se ha usado.

En el caso de la piscina de Madrid el efecto se agrava, porque la tarifa del Canal de Isabel II incorpora un **recargo estacional**: en el tramo alto, el término de aducción pasa de 1,7559 €/m³ en invierno a 2,6341 €/m³ entre el 1 de junio y el 30 de septiembre (Decreto 55/2024, BOCM n.º 130). El agua es un 50 % más cara justo en los meses en que hay que llenar la piscina.

### 3.4. Retorno de la inversión

El coste estimado del sistema completo es de unos 45 €. Si en una temporada se evitan tres o cuatro desbordamientos —una hipótesis conservadora, dado que el procedimiento actual se basa en calcular el tiempo a ojo—, el ahorro supera con holgura esa cifra.

**El sistema se amortiza en el primer verano**, y a partir de ahí todo lo que evita es ahorro neto.

### 3.5. Qué justifica el proyecto

El argumento económico es sólido, pero no es el único ni necesariamente el principal:

1. **El desperdicio es evitable por completo.** No se trata de consumir menos, sino de no tirar lo que ya se ha pagado.
2. **Hoy no se mide nada.** No existe ninguna cifra real de consumo de esta piscina, de modo que es imposible saber si una pérdida de agua se debe a la evaporación, al uso normal o a una fuga.
3. **El contexto hídrico.** La provincia de Almería es una de las zonas con mayor estrés hídrico de España, donde el agua no es solo un coste sino un recurso sujeto a restricciones.

El objetivo del sistema, por tanto, es doble: **eliminar un desperdicio evitable y generar el dato que hoy no existe**.

> **Nota sobre las cifras.** Los importes anteriores proceden de las tarifas publicadas y sirven para dimensionar el problema. Las cifras definitivas de este apartado se tomarán de una factura real de la vivienda, que recoge el tramo efectivamente aplicado y todos los conceptos del recibo.

---

## 4. Escasez hídrica y marco normativo

> **[PENDIENTE]** Media página. Almería como zona de estrés hídrico, y las restricciones por sequía que en los últimos años han afectado al llenado de piscinas en municipios andaluces. Sirve para sacar el proyecto del terreno del capricho doméstico y situarlo en un problema de recurso.
>
> Qué buscar: declaraciones de sequía de la Junta de Andalucía, decretos de restricciones que mencionen expresamente el llenado de piscinas, y algún indicador de estrés hídrico de la cuenca mediterránea andaluza.

---

## 5. Estado del arte

> **[PENDIENTE]** Tabla comparativa de las soluciones existentes, con precios reales. Las cuatro familias:
>
> 1. **Reguladores empotrados en el vaso** — se instalan en obra, mantienen el nivel por flotador mecánico.
> 2. **Reguladores de skimmer** — se colocan dentro del skimmer, sin obra.
> 3. **Reguladores portátiles** — se apoyan en el borde. Ejemplo documentado: regulador de nivel Naturclara, **222,16 €**.
> 4. **Domótica electrónica** — soluciones con sensor y control programable.
>
> Falta: dos o tres precios más para dar un rango en lugar de una cifra suelta, y comprobar si existe alguna solución comercial que registre el consumo.

---

## 6. Brecha detectada

> **[PENDIENTE]** Redactar. El razonamiento ya está hecho:
>
> Lo que las soluciones comerciales **sí** hacen bien: mantienen el nivel de forma fiable, son mecánicas y por tanto no fallan por software ni dependen de la red.
>
> Lo que **ninguna** cubre:
> - No miden el agua aportada.
> - No registran nada, de modo que no permiten detectar una fuga ni evaluar el ahorro.
> - No avisan de ninguna anomalía.
> - El regulador mecánico exige dejar la toma de agua **permanentemente abierta**, lo que traslada el riesgo en lugar de eliminarlo: si el flotador falla, el agua corre sin control.
>
> La brecha, por tanto, no está en mantener el nivel —eso ya está resuelto— sino en **saber qué está pasando**.

---

## 7. Objetivos y criterios de éxito

> **[PENDIENTE]** Es lo más importante que queda por escribir. Los objetivos ya los tienes de la propuesta; lo que falta son los **criterios de éxito**, es decir, cómo se comprueba que cada objetivo se ha cumplido. Un criterio de éxito es una afirmación verificable, no una intención.
>
> Ejemplos de la forma que deberían tener:
> - El nivel se mantiene dentro del rango durante toda la temporada sin intervención humana.
> - Ningún llenado termina en desbordamiento.
> - El sistema registra el volumen de cada llenado con un error inferior a un porcentaje dado.
> - Ante un fallo del sensor, el sistema corta el agua y avisa en lugar de seguir llenando.

---

## 8. Alcance y fases

> **[PENDIENTE]** Reutilizar lo que ya escribiste en la propuesta, con un cambio: la detección de fugas y la integración meteorológica pasan a una **segunda fase**.
>
> - **Fase 1.** Mantenimiento autónomo del nivel y registro del consumo.
> - **Fase 2.** Detección de pérdidas por comparación entre el consumo real y el esperado, y correlación con condiciones ambientales.

---

## 9. Supuestos y riesgos

> **[PENDIENTE]** Apartado corto. Los tres que ya están identificados:
>
> - **Alimentación eléctrica.** No está resuelto cómo se alimenta el nodo junto a la piscina.
> - **Cobertura de red.** No se ha comprobado el alcance Bluetooth entre la piscina y el punto donde se instalaría la pasarela.
> - **Incertidumbre del ahorro estimado.** La estimación del apartado 3 depende de cuántos desbordamientos se produzcan realmente al año, dato que hoy no se conoce porque nadie lo registra.

---

## 10. Referencias

Decreto 55/2024, de 22 de mayo, del Consejo de Gobierno, por el que se aprueban las tarifas del Canal de Isabel II. *Boletín Oficial de la Comunidad de Madrid*, 130, 1 de junio de 2024. https://www.canaldeisabelsegunda.es/documents/d/site/tarifas

Instituto Nacional de Estadística. (2026). *Estadística sobre el Suministro y Saneamiento del Agua. Año 2024*. https://www.ine.es/dyngs/Prensa/ESSA2024.htm

Ley 9/2010, de 30 de julio, de Aguas de Andalucía. *Boletín Oficial del Estado*, 208, 27 de agosto de 2010. https://www.boe.es/eli/es-an/l/2010/07/30/9/con

Resolución de 19 de julio de 2024, de la Dirección General de Tributos, Financiación, Relaciones Financieras con las Corporaciones Locales y Juego, por la que se autorizan las tarifas de abastecimiento de agua potable aprobadas por la Diputación de Almería y gestionadas por Gestión de Aguas del Levante Almeriense, S.A. (Galasa). *Boletín Oficial de la Junta de Andalucía*, 149, 1 de agosto de 2024. https://www.juntadeandalucia.es/boja/2024/149/35