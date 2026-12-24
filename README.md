# Volti (Page turner)

**[Español](#español) · [English](#english)**

<img src="images/volti.jpg" alt="Volti" width="420">

| | | |
| --- | --- | --- |
| <img src="images/volti_tres_cuartos.jpg" width="260"> | <img src="images/volti_lateral.jpg" width="260"> | <img src="images/volti_interior.jpg" width="260"> |
| <img src="images/prototipo_protoboard.jpg" width="260"> | <img src="images/prototipo_v1.jpg" width="260"> | |
| Prototipo en protoboard / Breadboard prototype | Primera versión / First version | |

*Fotos de la V2 / Photos show V2.*

---

## Español

**Volti** es un pedal Bluetooth para pasar las páginas de las partituras con el pie. Se conecta a la tablet, al móvil o al ordenador como si fuera un teclado y envía **flecha izquierda** y **flecha derecha**. Así funciona con casi cualquier app de partituras: forScore, MobileSheets, OnSong, piaScore o un simple lector de PDF.

El nombre viene de *volti subito* (V.S.), la indicación de las partituras que significa "pasa la página rápido".

### Características
- Dos pedales: **página anterior** (◄) y **página siguiente** (►).
- **Bluetooth LE HID**: no necesita drivers ni app propia.
- **Pantalla OLED** con una carita animada que mira hacia el pedal que pisas, saluda al conectarse y se pone triste si no la usas.
- **LED azul** de estado Bluetooth y **LED rojo** que destella con cada pulsación.
- **Batería recargable** por USB-C, con interruptor de encendido.
- Caja y tapa imprimibles en **PLA**, y botones en **TPU** para que sean blandos y silenciosos.

### Material

| Cantidad | Componente | Notas |
| --- | --- | --- |
| 1 | ESP32 DevKit | Cualquier ESP32 con BLE (no sirven ESP32-S2 ni ESP32-P4) |
| 1 | Pantalla OLED 0,96" SPI de 7 pines | SH1106. Si la tuya es SSD1306, ver [Pantalla](#pantalla) |
| 2 | Pulsador de panel de 7 mm, momentáneo | Uno por pedal |
| 2 | LED de 5 mm (opcional) | Uno azul (Bluetooth) y uno rojo (pulsación) |
| 2 | Resistencia para los LED | 220–330 Ω |
| 1 | Batería LiPo 3,7 V LP103454 | 34 × 54 × 10 mm |
| 1 | Cargador TP4056 USB-C | Con protección de batería |
| 1 | Elevador MT3608 | Ajustado a **5 V** antes de conectarlo |
| 1 | Interruptor de 12 mm | Encendido y apagado |
| 1 | Placa perforada 60 × 40 mm | Para el ESP32 y los conectores |
| — | Conectores JST XH | 1 de 7 pines (pantalla) y 5 de 2 pines (LED, pedales y alimentación) |
| 4 | Tornillos M3 | Cierre de la tapa |
| 2 | Tuercas extra para los pulsadores | Contratuerca bajo la tapa (ver [Montaje](#montaje)) |

### Conexiones

| ESP32 | Va a |
| --- | --- |
| GPIO 25 | Pulsador izquierdo (el otro terminal, a GND) |
| GPIO 26 | Pulsador derecho (el otro terminal, a GND) |
| GPIO 27 | LED azul (Bluetooth) a través de la resistencia, cátodo a GND |
| GPIO 14 | LED rojo (pulsación) a través de la resistencia, cátodo a GND |
| GPIO 18 | OLED SCL (D0) |
| GPIO 23 | OLED SDA (D1) |
| GPIO 5 | OLED CS |
| GPIO 19 | OLED DC |
| GPIO 21 | OLED RES |
| 3V3 / GND | OLED VCC / GND |

**Alimentación:** batería → TP4056 → interruptor → MT3608 (5 V) → VIN y GND del ESP32.

Los pulsadores usan la resistencia *pull-up* interna, así que no necesitan resistencias. Si conectas el LED rojo a 3,3 V en lugar de a GND, cambia `LED_ESTADO_ACTIVO_EN_LOW` a `true` en el código.

### Firmware
1. Instala el **Arduino IDE** y el núcleo **esp32 de Espressif** (versión 3.3.7 o superior) desde el Gestor de placas.
2. Desde el Gestor de librerías, instala **U8g2**, **HijelHID_BLEKeyboard** y **NimBLE-Arduino** (2.3.8 o superior).
3. Abre `firmware/volti/volti.ino`, elige tu placa ESP32 y súbelo.

#### Pantalla
El código está preparado para una pantalla **SH1106**. Si la tuya es **SSD1306** (muchas de 0,96" lo son), cambia en el código `U8G2_SH1106_128X64_NONAME_F_4W_SW_SPI` por `U8G2_SSD1306_128X64_NONAME_F_4W_SW_SPI`.

#### Probar sin montar nada
Con `#define MODO_SIMULACION_WOKWI true` el código funciona en el simulador [Wokwi](https://wokwi.com) con una pantalla I2C, sin Bluetooth.

### Impresión

Hay dos versiones de la caja. **Elige una**: las dos usan la misma electrónica, el mismo montaje y los mismos botones.

| Versión | Archivos | Medidas |
| --- | --- | --- |
| **V2** (la de las fotos) | `Volti_V2_caja.stl` y `Volti_V2_tapa.stl` | 182 × 93 mm |
| **V3 reducida** | `Volti_V3_reducida_caja.stl` y `Volti_V3_reducida_tapa.stl` | 166 × 93 mm |

Cada tapa tiene también una versión **sin agujeros para los LED** (`*_tapa_sin_LED.stl`), por si prefieres montarlo sin ellos. El código funciona igual con o sin LED.

La V3 es 16 mm más estrecha: aprovecha el hueco que sobraba en el interior. Las fotos de este proyecto son de la V2.

<img src="images/v3_reducida_render.png" alt="V3 reducida" width="420">

| Pieza | Material | Ajustes |
| --- | --- | --- |
| Caja | PLA | 0,2 mm, 3 paredes, 15 % de relleno, apoyada sobre la base |
| Tapa | PLA | 0,2 mm, 3 paredes. De pie, apoyada en el borde frontal recto, con soportes solo en el interior |
| Botón izquierdo y botón derecho (`Volti_boton_*_TPU.stl`) | **TPU 95A** | 0,2 mm, boca abajo (con la flecha sobre la cama), sin soportes |

Los botones en TPU son blandos y no hacen ruido al pisarlos. Se imprimen mejor en una impresora con extrusor directo.

### Montaje
1. Suelda el ESP32 y los conectores en la placa perforada siguiendo la tabla de conexiones.
2. **Ajusta el MT3608 a 5 V** con el multímetro antes de conectarlo al ESP32.
3. Monta los pulsadores en la tapa con **una tuerca por debajo y otra por encima**. La de debajo baja el pulsador 2 mm, y los botones están diseñados para esa altura. Si tu pulsador queda a otra altura, cambia el parámetro `bajada_pulsador` en el archivo de Fusion.
4. Coloca los botones de TPU a presión sobre el vástago de cada pulsador.
5. Coloca la pantalla, los LED, el interruptor, el cargador, el elevador y la batería en sus huecos.
6. Conecta los conectores JST y cierra la tapa con los 4 tornillos.

### Uso
1. Enciende el pedal. La pantalla muestra **BUSCANDO** y el LED azul parpadea rápido.
2. En la tablet, busca el dispositivo Bluetooth **Volti** y emparéjalo.
3. Cuando aparece **EMPAREJADO**, la carita saluda y el LED azul pasa a un destello lento.
4. Pedal izquierdo: **flecha izquierda** (página anterior). Pedal derecho: **flecha derecha** (página siguiente).

### Licencia
- **Código:** [MIT](LICENSE).
- **Modelos 3D:** [CC BY-SA 4.0](models/LICENSE.md).

---

## English

**Volti** is a Bluetooth foot pedal for turning sheet-music pages hands-free. It pairs with your tablet, phone or computer as a keyboard and sends **left arrow** and **right arrow**, so it works with almost any sheet-music app: forScore, MobileSheets, OnSong, piaScore or a plain PDF reader.

The name comes from *volti subito* (V.S.), the score marking that means "turn the page quickly".

### Features
- Two pedals: **previous page** (◄) and **next page** (►).
- **Bluetooth LE HID**: no drivers or companion app needed.
- **OLED screen** with an animated face that looks towards the pedal you press, waves when it connects and gets sad when you leave it alone.
- **Blue LED** for Bluetooth status and **red LED** that flashes on every press.
- **Rechargeable battery** over USB-C, with a power switch.
- Printable case and lid in **PLA**, and **TPU** buttons so they are soft and silent.

### Bill of materials

| Qty | Part | Notes |
| --- | --- | --- |
| 1 | ESP32 DevKit | Any ESP32 with BLE (not ESP32-S2 or ESP32-P4) |
| 1 | 0.96" 7-pin SPI OLED | SH1106. If yours is SSD1306, see [Display](#display) |
| 2 | 7 mm momentary panel push button | One per pedal |
| 2 | 5 mm LED (optional) | One blue (Bluetooth), one red (press) |
| 2 | LED resistor | 220–330 Ω |
| 1 | 3.7 V LiPo battery LP103454 | 34 × 54 × 10 mm |
| 1 | TP4056 USB-C charger | With battery protection |
| 1 | MT3608 boost converter | Set to **5 V** before connecting it |
| 1 | 12 mm switch | Power on/off |
| 1 | 60 × 40 mm perfboard | For the ESP32 and connectors |
| — | JST XH connectors | 1 × 7-pin (display) and 5 × 2-pin (LEDs, pedals, power) |
| 4 | M3 screws | To close the lid |
| 2 | Extra nuts for the push buttons | Lock nut under the lid (see [Assembly](#assembly)) |

### Wiring

| ESP32 | Goes to |
| --- | --- |
| GPIO 25 | Left push button (other terminal to GND) |
| GPIO 26 | Right push button (other terminal to GND) |
| GPIO 27 | Blue LED (Bluetooth) through the resistor, cathode to GND |
| GPIO 14 | Red LED (press) through the resistor, cathode to GND |
| GPIO 18 | OLED SCL (D0) |
| GPIO 23 | OLED SDA (D1) |
| GPIO 5 | OLED CS |
| GPIO 19 | OLED DC |
| GPIO 21 | OLED RES |
| 3V3 / GND | OLED VCC / GND |

**Power:** battery → TP4056 → switch → MT3608 (5 V) → ESP32 VIN and GND.

The push buttons use the internal pull-up, so they need no resistors. If you wire the red LED to 3.3 V instead of GND, set `LED_ESTADO_ACTIVO_EN_LOW` to `true` in the code.

### Firmware
1. Install the **Arduino IDE** and the **Espressif esp32** core (3.3.7 or later) from the Boards Manager.
2. From the Library Manager, install **U8g2**, **HijelHID_BLEKeyboard** and **NimBLE-Arduino** (2.3.8 or later).
3. Open `firmware/volti/volti.ino`, select your ESP32 board and upload.

#### Display
The code targets an **SH1106** display. If yours is an **SSD1306** (many 0.96" modules are), replace `U8G2_SH1106_128X64_NONAME_F_4W_SW_SPI` with `U8G2_SSD1306_128X64_NONAME_F_4W_SW_SPI`.

#### Try it without hardware
With `#define MODO_SIMULACION_WOKWI true` the code runs in the [Wokwi](https://wokwi.com) simulator with an I2C display and no Bluetooth.

### Printing

There are two versions of the case. **Pick one**: both use the same electronics, assembly and buttons.

| Version | Files | Size |
| --- | --- | --- |
| **V2** (the one in the photos) | `Volti_V2_caja.stl` and `Volti_V2_tapa.stl` | 182 × 93 mm |
| **V3 compact** | `Volti_V3_reducida_caja.stl` and `Volti_V3_reducida_tapa.stl` | 166 × 93 mm |

Each lid also comes in a version **without LED holes** (`*_tapa_sin_LED.stl`) if you prefer to build it without them. The code works the same with or without LEDs.

V3 is 16 mm narrower: it uses up the spare room inside. The photos in this project show V2.

<img src="images/v3_reducida_render.png" alt="V3 compact" width="420">

| Part | Material | Settings |
| --- | --- | --- |
| Case (*caja*) | PLA | 0.2 mm, 3 walls, 15 % infill, standing on its base |
| Lid (*tapa*) | PLA | 0.2 mm, 3 walls. Standing on its straight front edge, supports on the inside only |
| Left and right buttons (`Volti_boton_*_TPU.stl`) | **TPU 95A** | 0.2 mm, face down (arrow on the bed), no supports |

TPU buttons are soft and silent under your foot. They print best on a direct-drive printer.

### Assembly
1. Solder the ESP32 and the connectors on the perfboard following the wiring table.
2. **Set the MT3608 to 5 V** with a multimeter before connecting it to the ESP32.
3. Mount the push buttons in the lid with **one nut below and one above**. The lower nut drops the button by 2 mm, and the caps are designed for that height. If your button sits at another height, change the `bajada_pulsador` parameter in the Fusion file.
4. Press the TPU caps onto each push-button plunger.
5. Fit the display, LEDs, switch, charger, boost converter and battery in their slots.
6. Plug in the JST connectors and close the lid with the 4 screws.

### Use
1. Switch the pedal on. The screen shows **BUSCANDO** (searching) and the blue LED blinks fast.
2. On your tablet, look for the Bluetooth device **Volti** and pair it.
3. When **EMPAREJADO** (paired) appears, the face waves and the blue LED switches to a slow flash.
4. Left pedal: **left arrow** (previous page). Right pedal: **right arrow** (next page).

### License
- **Code:** [MIT](LICENSE).
- **3D models:** [CC BY-SA 4.0](models/LICENSE.md).
