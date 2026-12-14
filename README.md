# Restart Button

Un mod hecho con Claude para Geometry Dash (Geode). Tenía la idea porque da flojera pausar el juego cada vez que quieres reiniciar el nivel.

Añade un botón en pantalla para reiniciar el intento con un toque, sin abrir el menú de pausa. También funciona en modo práctica, en modo prueba y al probar niveles en el editor.

## Características

- Botón para reiniciar el nivel sin pausar.
- Funciona en nivel normal, modo práctica, modo prueba y playtest del editor.
- Mover el botón arrastrándolo: mantén pulsado unos 0.4 segundos y arrastra. La posición se guarda sola.
- Bloquear la posición para no moverlo sin querer.
- Elegir el icono, el color, el tamaño y la opacidad.
- Mostrarlo solo en modo práctica.
- Esconderlo mientras juegas, para que no estorbe.

## Ajustes

- **Opacidad del botón:** qué tan transparente se ve.
- **Segundos antes de esconder:** cuánto se ve al empezar cada intento, si tiene activado esconder.
- **Bloquear posición:** evita que el botón se mueva al mantenerlo pulsado.
- **Mostrar en el editor:** muestra el botón al probar un nivel en el editor.
- **Mostrar botón:** activa o desactiva el botón.
- **Icono:** replay, update, undo o play.
- **Color del botón:** original, rojo, verde, azul, amarillo, naranja, rosa, morado o cian.
- **Tamaño:** altura del botón.
- **Solo en modo práctica:** el botón solo aparece cuando estás en práctica.
- **Esconder mientras juegas:** el botón se vuelve invisible tras unos segundos, pero sigue funcionando si tocas su lugar.
- **Posición horizontal y vertical (%):** dónde se coloca en la pantalla.

Los cambios de icono, color y tamaño se aplican la próxima vez que entres a un nivel.

## Editor

Al probar un nivel en el editor (playtest), el botón reinicia la prueba. Fuera del playtest no se muestra. Se puede desactivar en los ajustes.

## Instalación

1. Descarga el archivo `.geode` desde Releases o desde Actions (Build Output).
2. Cópialo a la carpeta de mods de Geode.
3. Abre Geometry Dash. El mod aparece en la lista de mods de Geode.

En Android la carpeta suele ser `Android/media/com.geode.launcher/game/geode/mods`.

## Compatibilidad

- Geometry Dash 2.2091
- Geode 6
- Probado en Android

## Compilar

El proyecto trae un workflow de GitHub Actions (`.github/workflows/build.yml`). Al subir cambios se compila solo, y el `.geode` queda en los artefactos del build.

## Créditos

Hecho por josue con ayuda de Claude.
