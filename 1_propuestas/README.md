# Proyectos propuestos

Autor: Carmen Maeso Soler

## Control automático del nivel de agua de una piscina y detección temprana de fugas

### Descripción del problema

En casa de mis padres hay una piscina privada de cuyo mantenimiento se encargan ellos solos. Para que la piscina funcione correctamente y el agua se depure bien, el nivel del agua debe mantenerse a una altura determinada.

Debido al calor extremo del verano en el sur de España,donde se encuentra dicha piscina, la evaporación es alta y el nivel de agua baja con rapidez, de forma que debe rellenarse cada pocos días.

Actualmente, el llenado lo realizan ellos de forma completamente manual. Utilizan una manguera que dejan abierta cierto tiempo y tienen que acordarse de volver a cerrarla, calculando a ojo el tiempo que tarda en alcanzar el nivel deseado. Mis padres no tienen la costumbre de ponerse una alarma y en numerosas ocasiones se les olvida cerrarla a tiempo, provocando que la piscina se desborde. De forma que se dan dos problemas: malgastan un montón de agua y la piscina no queda en el nivel correcto. 

Además, es una piscina de gresite que tiene ya varios años, por lo que ya hemos sufrido alguna fuga en las juntas. Sería interesante llevar un registro del comportamiento del sistema para llevar un control de la cantidad que se evapora y la cantidad que se llena, para poder detectar con otras variables influyentes, como la temperatura, qué es una pérdida esperable y qué es una anomalía que podría venir de una fuga.


### Objetivos
- Mantener de forma autónoma el nivel de la piscina dentro del rango correcto, abriendo y cerrando el grifo de llenado sin intervención humana.
- Eliminar desbordamientos por olvido y reducir el consumo de agua asociado a estas.
- Registrar el volumen de agua aportado en cada llenado junto con la temperatura, construyendo un histórico que hoy no existe.
- Estimar cuál es la pérdida de agua esperable en cada momento en función de las condiciones ambientales,para distinguir evaporación normal de una pérdida anómala asociada a una fuga.

### Alcance
El sistema constaría de un sensor de nivel que detectará cuándo el agua está por debajo del nivel deseado y en tal caso,abrirá una válvula colocada en la toma de agua y lo cerrará al alcanzar dicho nivel. Ese dispositivo registrará también la temperatura y el agua aportada en cada llenado, para crear el histórico de datos que se utilizará posteriormente para detectar anomalías.

Los datos recogidos se enviarán a un pequeño servidor en la vivienda, que almacenará el histórico y mostrará los avisos correspondientes.

Por seguridad, para evitar desbordamientos en caso de fallo, la válvula se cerrará sola si hay un corte de luz y se mantendrá abierta durante un tiempo máximo limitado.

En una primera fase se implementaría el llenado automático y el registro de datos. El análisis para detectar fugas queda planteado como una segunda fase, ya que requiere un histórico. Queda fuera del alcance localizar el punto exacto de la fuga: el sistema únicamente avisa de que el consumo no es el esperado. Queda también por resolver la alimentación eléctrica, ya que la toma de agua se encuentra en un muro exterior sin enchufe cercano.

