# NEXUS ENGINE v0.1

Motor 3D propio en C++17 para Android (OpenGL ES 3.0). Esta version muestra:
suelo, cubo giratorio y esfera con texturas, luz direccional dinamica con brillo
especular, camara orbital y controles tactiles.

## Controles
- **Un dedo:** arrastrar para girar la camara.
- **Dos dedos:** pellizcar para acercar o alejar.

## Estructura
```
nexus-engine-v0.1/
├─ CMakeLists.txt              compilacion nativa (NDK)
├─ build.gradle, settings.gradle, gradle.properties
├─ .github/workflows/build.yml compila el APK en la nube
├─ app/
│  ├─ build.gradle
│  └─ src/main/
│     ├─ AndroidManifest.xml   NativeActivity -> libnexus.so
│     └─ cpp/main.cpp          android_main
└─ engine/
   ├─ Engine.h/.cpp            bucle principal y ciclo de vida
   ├─ core/                    Log.h, Math.h (Vec3, Mat4)
   ├─ platform/                EglContext, TouchInput
   ├─ rhi/                     Vertex.h
   │  └─ gles/                 Shader, Mesh, Texture (backend OpenGL ES)
   └─ renderer/                Renderer, Camera, Primitives
```

## Compilar desde el celular (sin PC)

### 1. Subir el proyecto a GitHub (Termux)
```
pkg update
pkg install git unzip
termux-setup-storage
cd ~
unzip ~/storage/downloads/nexus-engine-v0.1.zip
cd nexus-engine-v0.1
git init -b main
git add .
git commit -m "NEXUS ENGINE v0.1"
git remote add origin https://github.com/TU_USUARIO/nexus-engine.git
git push -u origin main
```
Antes crea un repositorio vacio llamado `nexus-engine` en github.com.
Al hacer `push`, el usuario es tu usuario de GitHub y la contrasena es un
**Personal Access Token** (GitHub > Settings > Developer settings > Tokens, permiso `repo`).

### 2. Obtener el APK
1. En el repositorio abre la pestana **Actions**. El flujo "Build NEXUS APK" arranca solo con el push (tarda unos minutos la primera vez).
2. Al terminar en verde, abre la ejecucion y baja `nexus-debug-apk` de **Artifacts**.
3. Extrae el ZIP descargado (app "Mis archivos") para obtener `app-debug.apk`.
4. Instalalo y permite "instalar apps desconocidas" si el telefono lo pide.

### 3. Si algo falla
- Rojo en Actions: abre el paso que fallo y copia el error.
- La app abre y se cierra: obten el registro con adb desde el propio telefono.
  1. Ajustes > Opciones de desarrollador > **Depuracion inalambrica** (activar) > "Vincular dispositivo con codigo".
  2. En Termux: `pkg install android-tools`
  3. `adb pair localhost:PUERTO_DE_VINCULACION` e ingresa el codigo.
  4. `adb connect localhost:PUERTO_DE_DEPURACION` (el puerto de la pantalla principal de Depuracion inalambrica).
  5. Abre la app y luego: `adb logcat -d | grep -iE "nexus|AndroidRuntime|libc|dlopen|FATAL" | tail -n 60`
  Las lineas `GL_VERSION`, `GL_RENDERER` y `FPS` confirman que el motor arranco.

## Siguiente version (v0.2)
Cargador glTF/GLB, camara libre con joystick virtual y primera pantalla de editor.
