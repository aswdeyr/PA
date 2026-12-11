# Proyecto Final: Juego en OpenGL

**Institución:** Centro de Investigación y de Estudios Avanzados del Instituto Politécnico Nacional (CINVESTAV) — Unidad Zacatenco  
**Materia:** Programación Avanzada  
**Profesor:** Cuauhtémoc Mancillas López  
**Alumno:** Garcia Franco Angel Erandy  

---

## Descripción General
El proyecto consiste en un videojuego tipo *Breakout* donde el objetivo principal es destruir un conjunto de bloques utilizando una pelota que rebota a lo largo de la pantalla. 

* **Mecánica del jugador:** Controla una pequeña plataforma en la parte inferior de la pantalla para evitar que la pelota salga de los límites inferiores.
* **Resistencia:** Cada bloque requiere ser golpeado **3 veces** para ser eliminado por completo.

---

## Arquitectura del Código
El juego fue implementado utilizando **C++**, **OpenGL** y **GLUT**. Su estructura está dividida en **3 clases principales**, aplicando principios de encapsulamiento donde todos los atributos son privados y solo se modifican mediante funciones públicas de acceso:

* **Clase `circulo`:** Se encarga de dibujar la pelota que rebota. Almacena su posición en pantalla, dirección y aceleración a lo largo de la partida.
* **Clase `juego`:** Controla la lógica general, detección de colisiones, cambios de dirección de la pelota y su posición. También gestiona el dibujado de los bloques y la plataforma, el color y vida de cada bloque, el puntaje, las vidas del jugador y el estado de inicio/fin del juego.
* **Clase `pantalla`:** Gestiona los elementos estéticos y audiovisuales, incluyendo el fondo del juego, la reproducción de música y el renderizado en pantalla de los puntajes y vidas restantes.

---

## Funcionamiento Técnico

### Detección de Colisiones
Las funciones de colisión evalúan la interacción entre la pelota y los demás objetos en pantalla:
1. Reciben la posición actual en `(x, y)` de la pelota junto con su radio.
2. Calculan los extremos de la pelota utilizando las funciones trigonométricas **seno** y **coseno** en los ángulos $0$, $\frac{\pi}{2}$, $\pi$ y $\frac{3}{2}\pi$.
3. Verifican si existe traslape o si se sobrepasaron las coordenadas de algún objeto en los ejes `X` o `Y`.
4. Al cumplirse las condiciones de impacto, detectan el ángulo de movimiento y el borde golpeado para recalcular la nueva dirección y generar el efecto de rebote.

### Generación Dinámica de Bloques
La distribución de los bloques se calcula automáticamente mediante una relación matemática que divide el espacio disponible en cada eje entre la cantidad total de bloques definidos. Gracias a esto, al modificar únicamente la constante que determina el número de bloques, el resto del código ajusta de forma automática las dimensiones y posiciones para dibujarlos correctamente.
