# Arquitectura de las pulseras LED de Shakira

En los conciertos de Shakira, el público recibe una **pulsera LED** que cambia de color al ritmo de la música. Con decenas de miles de pulseras encendiéndose a la vez, el estadio entero se convierte en parte del espectáculo: colores por zonas, parpadeos sincronizados y "olas" de luz que recorren las gradas.

Esta presentación analiza el sistema como un caso de **arquitectura IoT a gran escala**: unas **60.000 pulseras** que tienen que reaccionar **a la vez**, siendo **muy baratas** (se regalan), funcionando **con pilas** todo el concierto y **sin que el usuario configure nada**.

## Resumen de la arquitectura

El sistema se organiza en **4 capas**, y toda la comunicación va en un solo sentido, de la consola a las pulseras (**lazo abierto**):

| Capa | Qué hay | Cómo funciona |
|---|---|---|
| **Aplicación** | Programación del espectáculo | Antes de la gira se programan los *cues* (cambios de luz de cada canción) |
| **Procesamiento** | Consola de iluminación | Un *timecode* sincroniza los cues con la canción; el operador puede retenerlos o lanzarlos a mano |
| **Red** | DMX512 / Art-Net y emisores de infrarrojos | La consola trata cada emisor IR como un foco más, y el emisor envía la orden por **broadcast** a todas las pulseras de su zona |
| **Percepción** | La pulsera | Receptor IR, microcontrolador de 8 bits, LEDs RGB y pilas. Solo **escucha y obedece**: nunca transmite |

**Las ideas clave:**
- **Broadcast por infrarrojos:** cuesta lo mismo llegar a 10 pulseras que a 10.000, y la luz llega prácticamente al instante.
- **Fiabilidad por repetición:** la orden se repite cada pocos milisegundos; si una pulsera pierde una, recibe la siguiente.
- **Las olas** se hacen encendiendo los emisores por zonas, en orden. La pulsera no sabe dónde está.
- **Lo que se sacrifica:** nadie sabe cuántas pulseras se encendieron (lazo abierto), no hay autenticación y se generan muchos residuos si no se devuelven.

## Presentación

- [Presentación en Marp (Markdown)](presentacion.md)
- [Presentación en PDF](presentacion.pdf)

Hecha con **Marp** desde VS Code (extensión *Marp for VS Code*). Las imágenes están en la carpeta [`img/`](img/).