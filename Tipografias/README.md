# Tipografías de ejemplo

Datos para entrenar y probar la red. No están cubiertos por la licencia MIT del código del repositorio: cada elemento tiene su propio origen y sus propias condiciones, que se resumen al final de este archivo.

Cada tipografía necesita dos archivos con el mismo nombre base, `nombre.txt` y `nombre.bmp`. Al entrenar se crea además `nombre.bin` con la red. El formato está descrito en el [README principal](../README.md).

| Carpeta | Contenido | Caracteres | Tamaño de cada uno | Salidas de la red |
| :------ | :-------- | ---------: | :----------------- | ----------------: |
| `aaññ/` | A, a, Ñ, ñ. Es la prueba más chica | 4 | 10 × 20 px | 4 |
| `alfabeto/` | Letras, dígitos, acentos y signos | 88 | 10 × 20 px | 88 |
| `patentes/` | Letras y dígitos de patentes argentinas actuales | 36 | 24 × 45 px | 36 |
| `patentes_viejas/` | Letras, dígitos y espacio de patentes anteriores | 37 | 12 × 28 px | 37 |
| `mnist/` | 1000 dígitos manuscritos de MNIST | 1000 | 28 × 28 px | 10 |

## Archivos de apoyo

| Archivo | Para qué sirve |
| :------ | :------------- |
| `alfabeto/quijote.bmp` | Texto de 500 × 160 px para probar `procesar` |
| `patentes/*.bmp` (con nombre de patente) | Patentes completas, por ejemplo `ZM8464SN.bmp` |
| `patentes/GlNummernschildEng-XgWd.ttf` | Fuente con que se dibujó la tipografía de `patentes/` |
| `patentes_viejas/*.bmp` (con nombre de patente) | Patentes completas del formato anterior |
| `mnist/0xxxx.bmp` | Tiras de cinco dígitos de 28 × 28 px cada uno |
| `mnist/archivos.txt` | Indica de dónde descargar la base de datos original |

## Cómo se generaron

Los BMP y los `.txt` los generé fuera de este repositorio, dibujando cada carácter con la fuente indicada y ordenándolos en una sola fila, o tomando los dígitos de MNIST. Los programas que usé no los incluyo porque no son de mi autoría y no pude determinar su origen ni su licencia. El formato de una tipografía está descrito en el [README principal](../README.md), de modo que se pueden preparar tipografías propias con cualquier herramienta.

## Origen y licencias

Lo que sigue es lo que pude comprobar. En todos los casos, si el autor de un elemento publica condiciones distintas, valen las suyas.

| Elemento | Origen | Condiciones |
| :------- | :----- | :---------- |
| `patentes/GlNummernschildEng-XgWd.ttf` | Fuente *GL-Nummernschild-Eng* de Gutenberg Labo (2009–2011), basada en *FE-Mittelschrift* de Karlgeorg Hoefer. Sitio indicado en la fuente: http://gutenberg.sourceforge.jp/ | El texto de licencia está en los metadatos de la propia fuente: son «software libre» y se permite usarlas, copiarlas y distribuirlas, con o sin modificación, con fines comerciales y no comerciales. Se ofrecen sin garantía |
| `LicensePlate.ttf` (no incluida) | Fuente *License Plate*, versión 1.00 del 9 de diciembre de 2005, creada con Font Creator 5.0. Con ella se dibujó la tipografía de `patentes_viejas/` | Los metadatos de la fuente dicen «Typeface © (your company). 2005. All Rights Reserved», un texto de plantilla sin autor identificado, y no conceden permiso de redistribución. Por eso no se incluye el archivo `.ttf` |
| Fuente de mapa de bits `10x20` (no incluida) | Fuente con la que dibujé la tipografía de `alfabeto/`. No pude determinar su origen | Desconocidas. No incluyo el archivo de la fuente |
| Imágenes MNIST (`mnist/`) | Base de datos MNIST de Y. LeCun, C. Cortes y C. J. C. Burges. Los dígitos salen del conjunto de prueba (`t10k-images.idx3-ubyte` y `t10k-labels.idx1-ubyte`), disponibles en el repositorio https://github.com/golbin/TensorFlow-MNIST (carpeta `mnist/data`), como indica `mnist/archivos.txt` | No se verificaron las condiciones de la página original ni las de ese repositorio. La copia de MNIST en Hugging Face declara licencia MIT, un dato de terceros que no se verificó contra la página original |
