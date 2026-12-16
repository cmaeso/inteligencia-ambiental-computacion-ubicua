# Guion del vídeo demostración

**Duración objetivo: 2:00.** Se graba en bruto y se monta después acelerando las esperas.

Va dentro de la exposición, después de la diapositiva del panel de control, así que tiene que entenderse solo y sin voz: el montaje lleva rótulos.

---

## La decisión que lo simplifica todo

**Grabad con el panel en pantalla, no con el monitor serie.**

El panel enseña el estado en grande y con color, así que el espectador ve lo que pasa sin tener que leer líneas de texto. Y como aparece en todos los planos, no hace falta un plano aparte para las comunicaciones: el hecho de que el portátil muestre el estado sin ningún cable hasta la placa ya lo demuestra.

Si el panel no os funciona, el mismo guion vale con el monitor serie, pero subidle mucho el tamaño de letra.

---

## Antes de grabar

1. **Encuadre único:** la mano con el flotador, la protoboard con el LED y la pantalla del portátil, todo en el mismo plano. Así se ve la causa y el efecto sin cortar.
2. **Graba en horizontal.** Siempre.
3. **Luz de frente**, nunca una ventana detrás.
4. **Silencio.** El clic del relé y el zumbador tienen que oírse, y la voz se pone después.
5. **Tres segundos de margen** al principio y al final de cada toma.
6. **Repite cada toma dos o tres veces.** Grabar es barato; volver a montar el circuito, no.

---

## Planos

### 1 · El montaje · 0:00 – 0:12

Paneo lento de izquierda a derecha sobre el banco de pruebas, en un solo movimiento continuo.

**Rótulos** que van apareciendo según pasa la cámara: *flotador · microcontrolador · relé · electroválvula · caudalímetro*.

### 2 · Ciclo normal de llenado · 0:12 – 0:47

Bajas el flotador y **lo mantienes**.

| Qué debe verse | |
|---|---|
| El panel pasa a **CONFIRMANDO**, en ámbar | |
| A los 12 s pasa a **LLENANDO**, en azul | **se oye el clic del relé** |
| Subes el flotador | **REPOSO**, en verde, y aparecen los segundos y los litros |

**Montaje:** acelerar ×4 la espera de los 12 s, con un rótulo de *×4* en una esquina.

**Rótulo:** *Cierra por nivel, no por tiempo.*

### 3 · El descarte · 0:47 – 1:17

El plano más importante del vídeo.

Bajas el flotador, esperas unos ocho segundos y **lo subes antes de que pasen los doce**.

El panel entra en **CONFIRMANDO** y vuelve a **REPOSO**, con el motivo *descartado*. **Y el relé no suena.**

**Sin acelerar.** Esta espera es el contenido, no el relleno.

**Rótulo:** *Un bañista mueve el agua. El sistema no abre.*

Conviene **repetirlo dos veces seguidas**: la primera sorprende, la segunda se entiende.

### 4 · Bloqueo por avería · 1:17 – 1:47

Bajas el flotador y no lo sueltas.

El panel se queda en **LLENANDO** y al minuto pasa a **BLOQUEADO**, en rojo, con el motivo *tiempo maximo superado*. El LED parpadea rápido y **el zumbador pita**.

**Montaje:** acelerar ×8 el minuto de llenado y volver a velocidad normal justo antes del bloqueo. Deja que el zumbador pite **dos veces** antes de cortar, para que se entienda que es periódico.

**Rótulo:** *El nivel no sube: algo va mal. Corta y avisa.*

### 5 · Desbloqueo · 1:47 – 2:00

Pulsas el botón **Desbloquear** del panel.

Vuelve a **REPOSO**, el zumbador calla y el LED recupera el destello lento.

**Rótulo:** *No reintenta solo. Espera a una persona.*

Y ahí termina: plano quieto un par de segundos antes de cortar.

---

## Orden de grabación

No grabéis en el orden del guion:

1. Primero todos los planos de lógica seguidos: ciclo normal, descarte, bloqueo y desbloqueo
2. El paneo del montaje al final, cuando esté todo ordenado y presentable

---

## Si la válvula funciona con los 12 V

Añadid **quince segundos** entre los planos 2 y 3, y recortad el paneo del montaje a seis segundos para compensar.

Primer plano cerrado de la electroválvula con el relé en el encuadre. Al entrar en LLENANDO se oyen los dos clics seguidos, el del relé y el de la válvula.

**Rótulo:** *El relé separa la señal de la potencia. La válvula es lo único que toca el agua.*

Ese plano vale más que cualquier explicación de la arquitectura.
