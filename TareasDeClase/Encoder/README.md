# Encoder: interfaz del programador de riego "splendid"

## Qué hace

El programador obtiene de una API la cantidad de agua recomendada, y el usuario la ajusta **sin pantalla**, solo con un encoder rotativo y su pulsador:

- **Girar** el encoder ajusta un **factor entre 0.5 y 2.0** que multiplica la cantidad de la API.
- Cada **click** del pulsador **añade 5 litros** en ese momento.

Los valores se muestran en el Monitor Serie. En la prueba, la cantidad de la API está simulada (100 L).

## Montaje


| Encoder (IT31ENB) | XIAO ESP32C6 |
|---|---|
| Lado de 3 patas: derecha (A) | D4 |
| Lado de 3 patas: centro | GND |
| Lado de 3 patas: izquierda (B) | D5 |
| Lado de 2 patas: una | GND |
| Lado de 2 patas: otra (pulsador) | D6 |

## Cómo funciona

- Dentro del encoder hay un disco ranurado conectado a GND. Las patas A y B están en **pull-up**: una resistencia las mantiene en alto (3,3 V) cuando no tocan el disco. Al girar, se conectan a GND una detrás de otra, y el orden en que caen indica el **sentido de giro**. No hacen falta resistencias externas: se usan las internas del ESP32 con `INPUT_PULLUP`.
- La librería, por defecto, configura A y B con **pull-down**, así que al crear el encoder se le pasa `false` como último parámetro para que use **pull-up**.
- La librería solo trabaja con **números enteros**, así que uso un rango de **5 a 20** y lo divido entre 10. Así el factor va de **0.5 a 2.0 en pasos de 0.1**.
- El rango **no es cíclico** (`circleValues = false`): al llegar a 2.0 se queda ahí, en vez de saltar a 0.5. Para una cantidad de agua, saltar del máximo al mínimo sería confuso.
- La **aceleración está desactivada** para poder ajustar el factor con precisión.
- El pulsador tiene un **antirrebote** de 500 ms para no contar varios clicks por pulsación.

## Salida en el Monitor Serie


```
Factor: 1.0  |  API: 100 L x 1.0  +  extra: 0 L  =  TOTAL: 100.0 L
Factor: 1.1  |  API: 100 L x 1.1  +  extra: 0 L  =  TOTAL: 110.0 L
>> +5 litros
Factor: 1.1  |  API: 100 L x 1.1  +  extra: 5 L  =  TOTAL: 115.0 L
```

## Estado de la prueba

- El programa compila, se sube y muestra el factor y el total en el Monitor Serie.
- Al girar, el valor cambia, pero salta entre 1.0 y 1.1 en lugar de subir o bajar de forma continua. Probablemente es un **mal contacto** en uno de los cables de A o B en la protoboard: si una de las dos señales no llega bien, el ESP no puede saber el sentido de giro. También se puede probar a cambiar `ROTARY_ENCODER_STEPS` (1, 2 o 4).

## Código

Está en [`encoder_riego/encoder_riego.ino`](encoder_riego/encoder_riego.ino).
