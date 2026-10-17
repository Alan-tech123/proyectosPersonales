# Registro de Ventas

App Android sencilla para registrar ventas de punto de venta desde el teléfono. Todo se guarda **en el propio teléfono** (no necesita internet ni cuenta).

## Qué registra cada venta

| Campo | Notas |
|---|---|
| Artículo | Con sugerencias de artículos ya capturados |
| Piezas | Botones **−** / **+** o escribir el número |
| Costo | Precio **por pieza**; la app calcula el **total = piezas × costo** |
| Método de pago | Efectivo, Tarjeta o Transferencia |
| Comentarios | Opcional |

## Qué puedes hacer

- **Nueva venta** con un solo botón y formulario de una pantalla.
- Ver el **historial** agrupado por día (Hoy, Ayer, fecha), del más reciente al más antiguo.
- Ver el **total del día** y cuánto entró por cada método de pago.
- **Editar o eliminar** una venta: toca la venta en la lista.
- **Exportar a CSV** (icono de compartir, arriba a la derecha) para abrirlo en Excel o Google Sheets, o enviarlo por WhatsApp, correo, Drive, etc.

## Cómo instalarla en tu teléfono

El APK lo compila GitHub Actions automáticamente en cada cambio.

1. En GitHub abre la pestaña **Actions** de este repositorio y entra a la ejecución más reciente de **Compilar APK** (con la palomita verde).
2. Al final de la página, en **Artifacts**, descarga **registro-ventas-debug-apk** (es un `.zip`).
3. Descomprime el `.zip` y pasa el archivo `app-debug.apk` a tu teléfono (por Drive, correo, cable, etc.). También puedes hacer los pasos 1 y 2 directamente desde el navegador del teléfono.
4. Abre el archivo `app-debug.apk` en el teléfono. Si Android lo pide, permite **instalar apps de esta fuente** y confirma la instalación.

> Es un APK de pruebas (*debug*) firmado con la clave de depuración. Para actualizar a una versión nueva basta con instalar el APK más reciente encima; tus ventas se conservan.

## Tus datos

- Se guardan en una base de datos local (SQLite) dentro de la app y **permanecen al cerrar o reiniciar** la app.
- Si **desinstalas** la app se borran. Antes de desinstalar, exporta tus ventas a CSV.
- Android puede respaldarlas automáticamente en tu cuenta de Google (copia de seguridad del teléfono).

## Desarrollo

Requisitos: Android Studio (o JDK 17 + Android SDK 35).

```bash
./gradlew testDebugUnitTest   # pruebas unitarias
./gradlew assembleDebug       # genera app/build/outputs/apk/debug/app-debug.apk
```

Tecnología: Kotlin, Jetpack Compose (Material 3), Room (SQLite). `minSdk 26` (Android 8.0 o superior).

```
app/src/main/java/com/proyectospersonales/ventas/
├── MainActivity.kt        navegación entre las dos pantallas
├── data/                  entidad Sale, DAO y base de datos Room
├── ui/                    pantallas (inicio y formulario), ViewModel y tema
├── util/                  dinero (centavos) y resúmenes por día
└── export/                generación y envío del CSV
```
