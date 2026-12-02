# Amenity+ · Historial

Versiones de prueba `2.0.1-devN` de la rama `amenity-plus`. Las que pasaron por el aparato están marcadas con ✔.

## dev39 (1 dic 2026) · el motor FM sin el defecto de las multiplicaciones
- **Medidor de Marote** (todo al máximo, en el pico): B 16, T 49, F 10. Las voces son dos tercios del gasto: el
  segundo núcleo tiene sentido (análisis en el proyecto: `amenity-fork/analisis-segundo-nucleo.md`).
- `fm6_block` (preparación de cada bloque de 32 muestras de una voz FM): sus multiplicaciones de 64 bits pasan a
  funciones aparte, como pide felucca-bsp (docs/CPU.md: junto a lecturas de 16 bits pueden dejar un registro con un
  bit mal y colgar el FM-1). Venía así de antes y nunca se colgó, pero va a correr en los dos núcleos y a 396 MHz.
  Mismo sonido al bit (el simulador compara las 8 grabaciones de prueba); el build ya no marca ninguna función.

## dev38 (1 dic 2026) · CPU a 396 MHz (opcional) y tempo de Link exacto
- **Link en el aparato** (Marote, con Live 9.7 en la Mac por la red del FM-1): funcionó perfecto.
- El tempo que se mostraba "se movía unas décimas": era la estimación del reloj a partir de los pulsos. Mientras Link
  manda, ahora se muestra el tempo exacto de la sesión. La fase no cambia (ya estaba bien).
- **Fila CPU** en la página de conexiones: 360 / 396 MHz, **desde el próximo encendido** (fm1-base fija el reloj una
  vez, al arrancar). Viene en 360. Protecciones de fm1-base: un arranque que se cuelga o se cae en sus primeros 30 s
  hace que el siguiente sea a 360; el modo seguro arranca a 360; antes de cada reinicio y de cada actualización vuelve
  al reloj de fábrica, así que el instalador nunca corre acelerado. Si se eligió 396 y arrancó a 360, la fila lo dice
  en rojo (`396 FAILED`).

## dev37 (1 dic 2026) · batería calibrada en el lleno
- **Marote, con carga llena, desenchufado y radio apagada:** lectura 631, el indicador decía 80 %. La escala sube
  2,7 %: 631 es 100 % (617 → 82 %, 608 → 76 %). Las rayitas de la plataforma (531 / 561 / 591) quedan en 16 / 39 /
  65 %, cerca del 10 / 35 / 60 % que suponían. Falta el punto de casi vacía.

## dev36 (30 nov 2026) · Wi-Fi y Ableton Link
- **dev34 en el aparato** (Marote): X y ! en 0 en las tres pruebas, PK 85 / 83 / 82: estable.
- **Wi-Fi** con la pila propia de fm1-base (nada de JieLi) y **Ableton Link**. Página de conexiones: filas **WIFI**
  (OFF / AP, la red propia del FM-1 con su contraseña en pantalla / AUTO, las redes guardadas por USB) y **LINK**; la
  lista ahora se desplaza. Viene apagado: sin tocar nada, el FM-1 no prende la radio Wi-Fi.
- **El break sigue a la sesión de Link**: la sesión se convierte en un clock MIDI de 24 pulsos por tiempo, con la
  hora exacta de cada pulso, arrancando en el compás de la sesión. PLAY con peers arranca en el próximo compás; SELECT
  cambia el tempo de todos; start/stop de otros peers, seguido. En el simulador: fase exacta a la semicorchea,
  cambios de tempo y caída del peer.
- Lo que guarda el Wi-Fi (modo, redes, nombre y clave de la red propia; nunca una contraseña) va dentro del registro
  de ajustes que ya existía: **ningún sector de flash nuevo**. Un registro de dev34 se lee igual.
- Riesgo conocido: Wi-Fi y Link de esta versión de fm1-base no se midieron en un FM-1 (sí el mismo código en
  Optimist, con Live). Prender el Wi-Fi corta el sonido ~1 s.

## dev34 (30 nov 2026) · el gobernador y audio_ahead
- **dev33 en el aparato** (Marote): pico 78 % y "!2", todo al máximo más EDIT+GLO. El "!" cuenta bloques que pasaron
  el 90 %, y el gobernador recortaba voces en cada uno, sin dejar que audio_ahead absorbiera el pico.
- **Con audio_ahead, el gobernador recorta recién en el segundo bloque seguido** que pasa el 90 % (uno solo se absorbe).
- **Medidor** (EDIT mantenido), segunda línea: además de FM y "!", **X** = cortes de audio reales desde el encendido
  (en rojo si hubo alguno) y **PK** = el pico del medidor desde el encendido.

## dev33 (30 nov 2026) · un bloque adelantado
- **dev32 en el aparato** (Marote): fm1-base al día, pico de CPU 68 % (dev28: 73 %) con 2 voces cedidas; OCT y el
  Bluetooth apagado, bien. Batería: 617 → 72 %, 608 → 65 % (falta calibrar con carga llena y casi vacía).
- **audio_ahead**: el audio se calcula un bloque adelantado; un pico (el ataque de un acorde FM) puede durar hasta dos
  medios bloques sin cortar. 5,8 ms más de latencia.
- **Teclado y botones a 5000 lecturas por segundo** (antes 10000): ~4 % de CPU libre; una tecla tarda 2,2–4,4 ms.
- Los datos del firmware (repo, sitio, instalador, autor) apuntan al fork.

## dev32 (30 nov 2026) · fm1-base al día
- fm1-base de 317cb86 a e4863fa (189 cambios), todo lo nuevo apagado. Análisis en el proyecto.

## dev30 (29 nov 2026) · Amenity 2.1.1 y Bluetooth apagado
- **Mezcla con Amenity 2.1.1** (upstream): la historia de git reconectada con la de Presethead, así que sus próximos
  cambios entran con un merge normal. Entran la página de conexiones (EDIT tocado: Bluetooth MIDI, USB host, MIDI
  THRU), las correcciones del clock MIDI entrante (también por Bluetooth, y sigue tocando si el clock se corta), el
  historial de crashes y la pantalla de arranque.
- **OCT− / OCT+ como en upstream**: el break a medio o doble tiempo, sin tocar el tempo ni el clock. **Facility sigue
  a tempo**: ahora avanza con las semicorcheas del clock y no con las del break, y encuentra los golpes del break bajo
  sus pasos para seguir esquivando la caja.
- Lo demás, nuestro: HOME (mute del break), EDIT + HOME (break derecho), los slots. Al encender arranca con los valores
  de fábrica (no se adoptan los ajustes guardados de 2.1).
- **Bluetooth apagado**: fila RF en la página de conexiones; se recuerda al apagar el FM-1 y se lee antes de que
  arranque la radio.
- EDIT sigue siendo modificador (EDIT + HOME, EDIT + GLO, ENV + EDIT): la página de conexiones abre solo con un toque
  limpio. En esa página, SAVE no mutea el bajo.

## dev29 (27 nov 2026) · batería
- **Indicador de batería** en el encabezado de las dos páginas: una pila con el porcentaje (naranja bajo 35 %, roja
  y titilando bajo 15 %, USB en verde). Estimado de la lectura que ya hace la plataforma (sin cambios en fm1-base);
  con ENV mantenido, la lectura cruda para calibrarlo.
- dev28 en el aparato (Marote): el pico de CPU del test da 73 % y pierde solo 2 voces.

## dev28 (27 nov 2026) · hacks de beatmaking y semillas oscuras
- **Transiciones** (de los 50 hacks): intro con el gancho y sin notas largas (la armonía en su ritmo, el bajo desde
  la mitad, dos notas del gancho); filtro que se cierra en los últimos 4 compases del PRE y sin bajo en los últimos
  2; antes de un DROP, riser de ruido en el compás mudo y el último 1/8 en silencio total (sin colas de efectos; el
  break también, con FORM en +BRK); melodía doblada a la octava en estribillo y DROP.
- **Melodía:** el estribillo y el DROP repiten el gancho (la primera célula de la semilla) tres veces y cambian el
  final la cuarta; adornos de una semicorchea antes de notas largas.
- **Armonía:** sus4 que resuelve, iv prestado y dominante secundaria al final de la vuelta, según el estilo; lo-fi
  suave en la armonía de HIP HOP.
- **Semillas:** salen FUR ELISE, MINUET, GREENSLEEVES, GYMNOPEDIE, BADINERIE y ENTERTAINER (sonaban a cajita de
  música); entran KYRIE, REGIUM, MACABRE, PRELUDE, FUGUE, FUNERAL y PASSACAGLIA. Un slot guardado con una semilla
  elegida a mano puede cargar otra.
- **Sonidos:** ORCH HIT menos estridente y una octava más abajo; FLUTE TONE una octava arriba. Los stabs arrancan
  siempre en el 1 y van en corcheas.

## dev27 (27 nov 2026) · voces elegidas de oído
- **Banco de voces libres:** seis voces FM que se pueden publicar, junto al banco de fábrica. ROUND BASS (de
  SLOOP/Felucca, GPL-3.0), FLUTE TONE, DRAWBAR, STRING PAD y TREM BELL (de OpenDX7, MIT) y ORCH HIT, nuestro:
  un golpe de orquesta armado desde cero. Ninguna voz de Yamaha. Se generan con `tools/gen_fm6_free.py`.
- **Sonidos AUTO** (elegidos por Marote en la página de audición): JAZZ con ROUND BASS, PIANO 8 y BRASS 5;
  HIP HOP con FLUTE TONE y el pad STRING PAD; DUB con ROUND BASS y DRAWBAR (skank y bubble). VIBES toca TREM
  BELL. Los stabs que siguen a un BUILD (BREAKCORE y ACID) suenan en ORCH HIT.
- **CPU:** el bajo y la melodía de JAZZ y DUB pasan a ser FM. En el simulador, el costo FM medio sube (JAZZ
  25 → 33, DUB 5 → 15) y el pico de JAZZ llega a 54 de 56; el tiempo de render no sube. El gobernador recorta la
  armonía si hace falta. Medir EDIT+GLO en el aparato.

## dev26 (24 nov 2026) · recetas por estilo, R1–R3 y sonidos
- **Cada estilo con una referencia:** Venetian Snares, US3, The Prodigy, Gorillaz y High Tone. Progresiones nuevas
  CANTALOUPE (JAZZ), CLINT y PUENTE (HIP HOP) y ORIENTE (DUB); salen DESCENT, ROCK, MIXO e I-IV. Un slot guardado
  con una de esas carga la nueva del mismo lugar.
- **Centros:** JAZZ 116, ACID 140, HIP HOP 88. La velocidad de las pistas es la más cercana al centro (antes
  favorecía la normal), con margen para no saltar.
- **Acordes con color y sin roces:** voicings sin tónica (m11, 9, 13) en JAZZ y HIP HOP, y en el pad de DUB;
  ninguna parte forma un semitono con otra (la armonía cede a la melodía, el walking toma la otra dirección); la
  armonía baja 3 dB bajo la melodía y comp más ralo cuando la melodía está ocupada. Medido con la forma: roces
  15 % → 2 % en BREAKCORE, 9,5 % → 4,3 % en JAZZ, 6 % → 3 % en HIP HOP.
- **Sonidos AUTO:** BREAKCORE con SUB (REESE en el DROP); JAZZ con PIANO 2 y trompeta (BRASS); ACID con cuerdas
  STRING 5 y booms de SUB en el BREAKDOWN; HIP HOP con melódica (REED). Acento del acid 40 %, acorde de JAZZ
  arpegiado 20 ms, swing de HIP HOP 60.

## dev25 ✔ (estable, 19 nov 2026)
- **Test de CPU honesto:** las 8 voces con SYN PAD 1 y el brillo arriba, con los 6 operadores sonando (el test
  anterior era ~1,5 veces más liviano que el peor caso real).
- **Sin denormales:** las cuerdas pulsadas, los filtros sin entrada, las envolventes y el echo cortan a 0 los
  valores casi nulos, que en algunas FPU son muy lentos.
- **Gobernador nuevo** (como el de fm1_open): cada voz FM tiene un costo, hay un presupuesto que aprende y la
  armonía cede antes de que se corte el audio. El bajo y la melodía no se cortan nunca.
- Pantalla: `FM costo/presupuesto !n`.
- Medido: test de CPU 74 % de pico, sin cortes; tocando acid y dub, sin cortes.

## dev24 ✔ (19 nov 2026)
- El render va pista por pista entre eventos; es bit a bit igual al anterior.
- El núcleo FM6 y la mezcla con los efectos corren desde RAM.
- Primer gobernador de voces y medidor de CPU por partes (EDIT).
- Medido con el test anterior: 73–75 %, pico 76 % (antes 80–83 %, pico 85 %). Tocando con voces del banco
  aparecía `AUDIO OVERLOAD`: lo corrige dev25.
- (dev23 falló en el CI y no se publicó.)

## dev22 (19 nov 2026) · F7a, ritmo contra el break
- Las semillas clásicas en 3/4 y 3/8 se reescriben en 4/4.
- Las notas largas no caen en la caja, la armonía deja lugar a los ataques de la melodía y el jazz no hace
  comping en hemiola bajo la melodía.

## dev21 ✔ / dev20 (19 nov 2026) · F6d, FM6
- Motor DX7 (msfa/Dexed, port de Felucca) y el banco de fábrica del FM-1 en bajo, armonía y melodía.

## dev18–dev19 (19 nov 2026) · F6b–F6c, sonidos y armonía
- Cuerda pulsada (CLAVI, HARPSI, GUITAR, PLUCK), EPIANO, VIBES, FM BASS, DUB, FLUTE, BRASS, REED.
- La melodía escucha la armonía, y la aproximación del bajo va por grados de la escala. FINGER reemplaza a
  UPRIGHT.

## dev17 ✔ (18 nov 2026) · F6a, efectos
- Echo de cinta, reverb ROOM y SPRING, chorus, pan, throws y vista FX de Facility.

## dev16 ✔ / dev15 (18 nov 2026) · F5–F5b, groove y expresión
- Swing y humanize por estilo y por pista, acentos y strum.
- Expresión de la melodía con reglas de interpretación y sin timing aleatorio.

## dev3 ✔ y anteriores · F1–F4
- Esqueleto de Facility: estilos, forma de tema, slots y melodía (prototipo).
