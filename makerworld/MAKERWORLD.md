# Texto para MakerWorld / MakerWorld listing text

Copia cada bloque en su campo al publicar el modelo.
Copy each block into its field when you publish the model.

---

## Título / Title

Volti (Page turner) – Bluetooth sheet music foot pedal | Pedal pasapáginas para partituras

## Resumen corto / Short summary

Pedal Bluetooth con ESP32 para pasar páginas de partituras con el pie. Pantalla OLED con carita animada, batería recargable por USB-C y botones blandos de TPU.
ESP32 Bluetooth foot pedal to turn sheet-music pages hands-free. Animated OLED face, USB-C rechargeable battery and soft TPU buttons.

## Etiquetas / Tags

page turner, sheet music, pedal, bluetooth, esp32, musician, tablet, forscore, oled, partituras, pasapáginas, tpu

## Categoría / Category

Gadgets / Electronics

## Licencia / License

CC BY-SA 4.0 (código / code: MIT, en GitHub)

---

## Descripción (español)

**Volti** es un pedal Bluetooth para pasar las páginas de las partituras con el pie, sin soltar el instrumento. Se conecta a la tablet, al móvil o al ordenador como si fuera un teclado y envía **flecha izquierda** y **flecha derecha**. Así funciona con casi cualquier app de partituras: forScore, MobileSheets, OnSong, piaScore o un lector de PDF.

El nombre viene de *volti subito* (V.S.), la indicación de las partituras que significa "pasa la página rápido".

**Lo que tiene**
- Dos pedales: página anterior ◄ y página siguiente ►.
- Pantalla OLED con una carita animada que mira hacia el pedal que pisas, saluda al conectarse y se pone triste si no la usas.
- LED azul de estado Bluetooth y LED rojo de pulsación.
- Batería recargable por USB-C, con interruptor de encendido.
- Botones de TPU: blandos y silenciosos al pisarlos.

**Dos versiones de la caja (elige una)**
- **V2** (182 × 93 mm): la de las fotos.
- **V3 reducida** (166 × 93 mm): 16 mm más estrecha. Misma electrónica, mismo montaje y mismos botones.
- Cada tapa tiene también una versión **sin agujeros para los LED**.

**Piezas para imprimir**
- **Caja**: PLA, 0,2 mm, 3 paredes, 15 % de relleno, apoyada sobre la base.
- **Tapa**: PLA, 0,2 mm, 3 paredes. De pie, apoyada en el borde frontal recto, con soportes solo en el interior.
- **Botón izquierdo y botón derecho**: TPU 95A, 0,2 mm, boca abajo, sin soportes. Mejor en una impresora con extrusor directo.

Las fotos son de la V2, impresa en **PLA Navy Blue de Elegoo**.

**Electrónica**
ESP32, pantalla OLED de 0,96" SPI de 7 pines (SH1106), 2 pulsadores de panel de 7 mm, 2 LED de 5 mm, batería LiPo LP103454, cargador TP4056 USB-C, elevador MT3608, interruptor de 12 mm, placa perforada de 60 × 40 mm, conectores JST XH y 4 tornillos M3.

**Código, esquema de conexiones y montaje completo en GitHub:** [ENLACE A TU REPOSITORIO]

**Montaje (resumen)**
1. Suelda el ESP32 y los conectores en la placa perforada.
2. Ajusta el MT3608 a 5 V antes de conectarlo.
3. Monta los pulsadores en la tapa con una tuerca por debajo y otra por encima. Los botones están diseñados para que el pulsador baje 2 mm.
4. Coloca los botones de TPU a presión sobre los pulsadores.
5. Coloca el resto de componentes, conecta y cierra con los 4 tornillos.
6. Empareja el dispositivo Bluetooth **Volti** con tu tablet.

---

## Description (English)

**Volti** is a Bluetooth foot pedal for turning sheet-music pages without taking your hands off the instrument. It pairs with your tablet, phone or computer as a keyboard and sends **left arrow** and **right arrow**, so it works with almost any sheet-music app: forScore, MobileSheets, OnSong, piaScore or a PDF reader.

The name comes from *volti subito* (V.S.), the score marking that means "turn the page quickly".

**Features**
- Two pedals: previous page ◄ and next page ►.
- OLED screen with an animated face that looks towards the pedal you press, waves when it connects and gets sad when you leave it alone.
- Blue Bluetooth status LED and red press LED.
- USB-C rechargeable battery with a power switch.
- TPU buttons: soft and silent under your foot.

**Two case versions (pick one)**
- **V2** (182 × 93 mm): the one in the photos.
- **V3 compact** (166 × 93 mm): 16 mm narrower. Same electronics, assembly and buttons.
- Each lid also comes in a version **without LED holes**.

**Parts to print**
- **Case**: PLA, 0.2 mm, 3 walls, 15 % infill, standing on its base.
- **Lid**: PLA, 0.2 mm, 3 walls. Standing on its straight front edge, supports on the inside only.
- **Left and right buttons**: TPU 95A, 0.2 mm, face down, no supports. Best on a direct-drive printer.

The photos show V2, printed in **Elegoo Navy Blue PLA**.

**Electronics**
ESP32, 0.96" 7-pin SPI OLED (SH1106), 2 × 7 mm panel push buttons, 2 × 5 mm LEDs, LP103454 LiPo battery, TP4056 USB-C charger, MT3608 boost converter, 12 mm switch, 60 × 40 mm perfboard, JST XH connectors and 4 × M3 screws.

**Code, wiring and full assembly guide on GitHub:** [LINK TO YOUR REPOSITORY]

**Assembly (summary)**
1. Solder the ESP32 and the connectors on the perfboard.
2. Set the MT3608 to 5 V before connecting it.
3. Mount the push buttons in the lid with one nut below and one above. The caps are designed for the button sitting 2 mm lower.
4. Press the TPU caps onto the push buttons.
5. Fit the rest of the parts, plug everything in and close with the 4 screws.
6. Pair the Bluetooth device **Volti** with your tablet.
