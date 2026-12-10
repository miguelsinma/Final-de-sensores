# Proyecto final sensores

Iván Pedraza Martínez y Miguel Sineiro María

## Idea

El objetivo de nuestro proyecto es el diseño de un semáforo unidireccional con barrera automatizada capaz de regular el paso tanto de vehículos como de peatones basándose en la lectura de los sensores sobre el tráfico en el tramo de la vía en el que se coloque. Para ello emplea un sensor de ultrasonidos HC-SR04 para detectar coches, un sensor PIR para peatones y un sensor LDR para medir la iluminación, junto con un servomotor Parallax Feedback que acciona la barrera, LEDs rojo y verde para señalar el estado y un zumbador que indica mediante pitidos el tiempo restante antes de cada cambio. Este semáforo variará de comportamiento dependiendo del momento del día grácias a un LDR ya que se asume una variación de la afluencia dependiendo del momento del día.

## Pasos

Primero tenemos que desarrollar cada ciclo, da igual cual, preferiblemente el de día ya que es más fácil y para el de noche solo tenemos que cambiar un par de cosas. Por mi parte estoy creando el momento del inicio pero tengo un par de problemas de lógica.

Vale me he calentado y he hecho todo el programa para cuando es de día, falta la parte de noche, si hay algo que no ves o no entiendes preguntame y te lo explico, me he tirado toda la tarde haciendolo, no lo he probado, solo le he preguntado a la IA si compilaria y me ha dicho que si.

Debería de poner comentarios enriquecidos y tal para explicarlo bien todo, pero me da palo hacerlo ahora, si eso mañana

## Problemas

1. Tengo que ponerme a buscar con el servo el valor exacto en el que se hace 0 en sentido gorario y antihorario para poder igualar las velocidades de bajada y de subida porque si no la barrera se va a estar cambiando de posición y se va a quedar en cualquier lado. Luego, no tengo muy claro si para el servo nos hace falta el cable de feedback ya que podemos sacar los valores directamente de la práctica 7, pero igual no les mola que quede así el proyecto, dime y veo a ver como montarlo y como configurarlo.

2. Antes parpadeaba cada 250 ms, propongo moverlo a 500 ya que 250 es muy poco: `bool parpadeo = (millis() / 500) %2;` y a 250 cuando quedan menos de 10 segundos

3. Aún no están hechas las funciones para mover la barrera, si quieres hacerlas y ajusto yo los valores cuando me ponga perfecto.

## Datos

Para el ultrasonidos he copiado los valores que pusimos en la práctica, lo único que he cambiado ha sido la distancia de detección que he puesto que sea mayor que 10 cm, y que como mucho alcance a 34cm no vaya a ser que se raye, lo que no se si es poco, pero como pongo en el código, va dependiendo de como lo queramos montar. Y el umbral del LDR luego me pongo a buscarlo que ahora no es tan relevante, lo que si hace falta es como el antirrebote del encoder creo que era, para así que no se raye con cuanta luz hay.