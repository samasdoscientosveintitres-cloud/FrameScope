# FrameScope v0.1.0-beta.1 — ESTADO: SIN COMPILAR TODAVÍA

El código y el workflow NO se han ejecutado. El primer build real ocurrirá en GitHub Actions.
No hay ningún .geode en este paquete; los .geode los genera GitHub.

## Compilar desde el celular (solo navegador)
1. Creá un repositorio en github.com (público = minutos de Actions gratis).
2. Add file > Create new file. En el nombre escribí la ruta completa (con barras crea carpetas)
   y pegá el contenido. Archivos: mod.json, CMakeLists.txt, src/main.cpp, src/FrameWindow.hpp,
   .github/workflows/build.yml
3. Antes de commitear mod.json, cambiá CAMBIAME (id y developer) por tu usuario, en minúsculas.
4. Pestaña Actions > "Build FrameScope" > Run workflow (o se ejecuta solo con cada commit).
5. Al terminar, entrá a la ejecución > sección Artifacts: FrameScope-Windows, FrameScope-Android64,
   FrameScope-Android32, FrameScope-macOS. Cada uno contiene un .geode real de esa plataforma.

## Si falla
- Entrá al job rojo > paso "Build": ahí está el error completo del compilador.
- Log completo: menú ⋯ > Download log archive.
- Pegá el error aquí y lo corrijo.
- Las plataformas son independientes (fail-fast desactivado): si macOS falla, Windows y Android igual se publican.

## Qué verifica el workflow
- Instala CMake y Ninja si faltan; el Geode CLI y el SDK los instala la acción geode-sdk/build-geode-mod.
- Tras compilar, abre el .geode (es un zip) y exige que contenga el binario de su plataforma
  (.dll Windows, .so Android, .dylib macOS). Si no, el job falla. No se renombra nada.

## Instalar
- Windows: copiar el .geode a la carpeta geode/mods del juego (Geode 6.x, GD 2.2091).
- Android: usar el .geode de Android64 (la mayoría de teléfonos). Copiarlo a la carpeta de mods
  de Geode o instalarlo desde el menú de Geode. Requiere el launcher de Geode compatible con 2.2091.
- macOS: copiar a geode/mods. Requiere GD 2.2091 en macOS con Geode 6.x (soporte no probado por mí).

## Estado funcional (sin probar)
Implementado: detección de salto, contador, marcadores, ajustes.
Pendiente: trayectoria continua, Frame Window real (solo interfaz, siempre "desconocido"), ajustes en vivo.
iOS: no incluido.
