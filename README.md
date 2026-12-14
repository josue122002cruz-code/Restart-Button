# Restart Button

Un mod hecho con Claude para Geometry Dash (Geode). Tenía la idea porque da flojera pausar el juego cada vez que quieres reiniciar el nivel.

Añade un botón en pantalla para reiniciar sin pausar, y otro para salir del nivel con confirmación.

## Características

- Botón para reiniciar el nivel sin pausar.
- Botón extra para salir del nivel, con confirmación ("No" / "Si").
- Mover los botones arrastrándolos: mantén pulsado unos 0.4 segundos y arrastra. La posición se guarda sola.
- Ajustes para cada botón: mostrar u ocultar, icono, tamaño, posición, solo en modo práctica y esconder mientras juegas.
- Opacidad común para los botones y tiempo antes de esconderlos.

## Ajustes

- **Opacidad de los botones:** qué tan transparentes se ven.
- **Segundos antes de esconder:** cuánto se ve el botón al empezar cada intento, si tiene activado esconder.
- **Mover arrastrando:** activa o desactiva el arrastre en el nivel.
- **Mostrar botón:** activa o desactiva cada botón.
- **Icono:** reiniciar (replay, update, undo, play) y salir (close, back, stop).
- **Tamaño:** altura del botón.
- **Solo en modo práctica:** el botón solo aparece en práctica.
- **Esconder mientras juegas:** el botón se vuelve invisible tras unos segundos, pero sigue funcionando si tocas su lugar.
- **Posición horizontal y vertical (%):** dónde está el botón en la pantalla.

Los cambios de icono, tamaño y posición se aplican la próxima vez que entres a un nivel.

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
