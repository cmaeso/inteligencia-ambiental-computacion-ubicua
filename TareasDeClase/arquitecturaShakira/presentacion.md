---
marp: true
lang: es
paginate: true
title: Arquitectura de las pulseras de Shakira
style: |
  section { font-family: "Segoe UI", Helvetica, Arial, sans-serif; font-size: 27px; color: #1f1630; background: #fff; place-content: start; padding: 56px 70px; }
  h1, h2 { color: #6b21a8; }
  h2 { font-size: 40px; margin-bottom: 18px; }
  strong { color: #6b21a8; }
  table { font-size: 24px; }
  section.portada { background: #2a1245; color: #fff; place-content: center start; }
  section.portada h1 { color: #facc15; font-size: 58px; }
  section.portada strong { color: #facc15; }
---

<!-- _class: portada -->
<!-- _paginate: false -->

# Las pulseras LED de Shakira

Arquitectura IoT de un estadio con 60.000 dispositivos

Inteligencia Ambiental y Computación Ubicua

---

## El problema

60.000 pulseras tienen que cambiar de color **a la vez**, al ritmo de la música.

Además, cada pulsera debe:

- ser **muy barata**, porque se regala
- funcionar **con pilas** durante todo el concierto
- no necesitar **ninguna configuración** del usuario

Una conexión individual no sirve: a 1 ms por pulsera, la última se encendería **un minuto después** que la primera.

---

## Arquitectura en 4 capas

![w:1060](img/capas.svg)

<!-- Todas las flechas bajan: es control en lazo abierto. Las pulseras no confirman, no informan de su batería ni de su posición. -->

---

## Percepción: la pulsera

| Componente | Función |
|---|---|
| Receptor de infrarrojos | Convierte la luz IR en señal digital |
| Microcontrolador de 8 bits | Decodifica la orden y controla los LEDs |
| 2 LEDs RGB (normalmente) | Dan el color, regulado con PWM |
| 2 pilas CR1632 | 6 V para todo el concierto |

Está casi siempre **dormida**: despierta al detectar señal, obedece y vuelve a escuchar. **Nunca transmite.**

*Datos de desmontajes de aficionados: PixMob, el fabricante, no publica el diseño.*

---

## Red: del transmisor a la pulsera

- **Broadcast:** el emisor ilumina una zona y todas sus pulseras reciben la misma orden. Cuesta lo mismo llegar a 10 que a 10.000.
- **Instantáneo:** la luz recorre 200 m en 0,67 µs.
- **Portadora (~38 kHz):** el emisor parpadea a una frecuencia fija y el receptor filtra el sol y los focos.
- **Sin confirmación:** la orden se repite cada ~6,3 ms. Si una pulsera pierde una, recibe la siguiente.
- **Muchos emisores:** cubren el estadio desde varios ángulos para evitar sombras.

<!-- 38 kHz es lo habitual en electrónica de consumo; el protocolo real de PixMob es propietario. -->

---

## Red: de la consola al transmisor

**DMX512**, el estándar de la iluminación de espectáculos:

- Cable con señal diferencial **RS-485**, a 250 kbit/s
- Un **universo** son 512 canales de 1 byte (0-255)
- Envía el **estado completo** unas 44 veces por segundo, aunque nada cambie

**Art-Net y sACN** llevan muchos universos por Ethernet, sobre **UDP**. No se usa TCP porque un dato retransmitido ya llegaría obsoleto.

El **transmisor IR** es la pasarela: para la consola es un foco más, con canales como rojo, verde, azul, efecto y velocidad.

---

## Procesamiento y aplicación

- **Antes de la gira** se programan los *cues*: los cambios de luz de cada canción.
- **En el concierto**, un *timecode* le dice a la consola en qué punto de la canción está.
- **El operador** puede retener o lanzar un cue a mano si Shakira alarga un estribillo.

Desde la consola hasta el LED pasan unos **10-40 ms**. No se nota, porque todas las pulseras de una zona se encienden a la vez.

---

## ¿Cómo se hace una ola?

![w:1060](img/ola.svg)

La pulsera **no sabe dónde está**. Cada emisor apunta a una zona y la consola los enciende **en orden**. Con más zonas, la ola se ve más fluida.

---

## ¿Por qué infrarrojos?

| | IR (estadios) | Bluetooth LE | Radio sub-GHz |
|---|---|---|---|
| **60.000 pulseras** | Excelente | Limitado | Bueno |
| **Efectos por zonas** | Fáciles | Difíciles | Difíciles |
| **Coste por unidad** | Muy bajo | Bajo-medio | Bajo-medio |
| **Consumo** | Muy bajo | Bajo | Bajo-medio |
| **Punto débil** | Necesita línea de visión | Banda de 2,4 GHz saturada | Atraviesa las gradas |

---

## Ventajas y límites

**Lo que funciona**
- Dispositivos simples e inteligencia centralizada en la consola
- Fiabilidad por repetición: se envía el estado, no el evento

**Lo que se sacrifica**
- **Lazo abierto:** nadie sabe cuántas pulseras se encendieron de verdad
- **Seguridad:** no hay autenticación; un emisor IR casero podría controlar las cercanas
- **Residuos:** miles de pilas y circuitos por concierto si no se devuelven

---

## Conclusión

La pulsera solo **escucha y obedece**. Toda la inteligencia está en la consola y en la colocación de los emisores.

Por eso el sistema es barato, consume poco y funciona igual con 100 pulseras que con 60.000.

**Fuente:** «Caso de estudio: la arquitectura IoT de las pulseras LED en el concierto de Shakira», documento del aula virtual.
