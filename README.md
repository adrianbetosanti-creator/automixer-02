# AUTOMIXER — 0.2 integración experimental (ver ETAPA2.md)
Código fuente sin compilación verificada. No usar en eventos todavía.

## macOS
Instalar Xcode Command Line Tools (`xcode-select --install`), CMake y Git. SQLite debe estar disponible para CMake. Desde esta carpeta:
```
cmake -S . -B build -G Xcode
cmake --build build --config Release
```
Buscar AUTOMIXER.app dentro de build/AUTOMIXER_artefacts/Release.

## Windows 10/11 x64
Instalar Visual Studio 2022 con Desarrollo de escritorio con C++, CMake, Git y vcpkg. En PowerShell, con VCPKG_ROOT apuntando a la instalación de vcpkg:
```
& "$env:VCPKG_ROOT/vcpkg.exe" install sqlite3:x64-windows
cmake -S . -B build -A x64 "-DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build --config Release
```
Buscar AUTOMIXER.exe en build/AUTOMIXER_artefacts/Release. Conservar las DLL necesarias junto al ejecutable.

La configuración descarga JUCE 8.0.6; requiere internet inicialmente. Versión elegida provisionalmente para reproducibilidad. Revisar licencia AGPL/comercial de JUCE antes de distribuir. SQLite es una dependencia externa. Referencias: https://github.com/juce-framework/JUCE ; https://docs.juce.com/ ; https://sqlite.org/docs.html ; https://learn.microsoft.com/vcpkg/ .

## Prueba manual
Importar dos archivos locales sin DRM, seleccionar uno y cargar A, seleccionar otro y cargar B. Reproducir A y pulsar Mezclar A a B (8 segundos aproximados, control por temporizador de interfaz). El deslizador superior es crossfader y el inferior volumen. Cerrar y abrir para verificar persistencia. Los archivos originales no se modifican. Probar archivos inexistentes y formatos no admitidos. No se garantiza ausencia de saturación o cortes.

## Pendiente
No hay análisis BPM, metadatos musicales, importación recursiva, Smart Link, mezcla autónoma, sincronización de pulsos, interfaz híbrida ni instaladores. La lectura de audio no tiene búfer anticipado; no está optimizada para 20.000 pistas. La búsqueda es lineal. Las propuestas 12–16 siguen pendientes. El diseño visual es una interfaz mínima de prueba. No se ha comprobado compilación en ningún sistema.
