*Este proyecto ha sido creado como parte del currículo de 42 por arozados, jcervera.*

# push_swap

> Porque Swap_push no suena tan natural.

## Descripción

**push_swap** es un proyecto de algoritmia de 42: ordenar una pila (`stack a`) de
números enteros usando una segunda pila auxiliar (`stack b`) y un conjunto muy
limitado de instrucciones (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`,
`rrb`, `rrr`), minimizando el número de operaciones generadas.

El programa recibe la lista de enteros por argumentos, calcula la secuencia de
instrucciones más corta posible para dejar `a` ordenado de forma ascendente y la
imprime por `stdout`, una instrucción por línea.

En lugar de implementar un único algoritmo de ordenación, el proyecto integra
**cuatro estrategias distintas** con clases de complejidad diferentes y un modo
**adaptativo** que elige automáticamente la más adecuada según cuán desordenada
esté la entrada (ver [Algoritmos implementados](#algoritmos-implementados)).

## Instrucciones

### Compilación

```sh
make        # compila libft y genera el binario push_swap
make clean  # elimina los .o
make fclean # elimina .o y el binario
make re     # fclean + all
```

El `Makefile` compila primero `libft` (con su propio `Makefile`, en `libft/`) y
después enlaza `push_swap`, usando `cc` con `-Wall -Wextra -Werror`, sin relink.

### Ejecución

```sh
./push_swap [--simple|--medium|--complex|--adaptive] <lista de enteros>
```

- La lista de enteros es el `stack a` inicial (el primer argumento queda encima
  de la pila).
- El selector de estrategia es **opcional**:
  - `--simple`: fuerza el algoritmo O(n²) (*selection sort* adaptado).
  - `--medium`: fuerza el algoritmo O(n·√n) (*chunk sort*).
  - `--complex`: fuerza el algoritmo O(n log n) (*radix sort*).
  - `--adaptive`: fuerza el modo adaptativo. **Es el comportamiento por
    defecto** si no se indica ningún selector.
- Sin argumentos, el programa no imprime nada y devuelve el control.
- Ante cualquier entrada inválida (no enteros, fuera de rango de `int`,
  duplicados, flag mal escrito, etc.) se imprime `Error` en `stderr`.

```sh
$ ./push_swap 2 1 3 6 5 8
sa
pb
pb
pb
ra
rb
ra
rb
pa
pa
pa
```

### Modo benchmark (`--bench`)

El flag opcional `--bench` añade, en `stderr`, un informe tras la ordenación con
el índice de desorden, la estrategia y clase de complejidad usadas, el total de
operaciones y el desglose por tipo de operación. El flujo de instrucciones
normal sigue yendo por `stdout`, por lo que ambos se pueden separar fácilmente:

```sh
$ ARG="4 67 3 87 23"; ./push_swap --bench --adaptive $ARG 2> bench.txt
$ cat bench.txt
[bench] disorder index: 40.00%
[bench] strategy: adaptive (chunk sort) - O(n*sqrt(n))
[bench] total operations: 13
[bench] sa: 0
[bench] sb: 0
...
```

### Verificar el resultado

El proyecto no incluye (bonus no implementado) un `checker` propio. Para validar
el resultado a mano se puede comprobar que, tras aplicar la secuencia impresa
sobre la pila de entrada, ésta queda ordenada de forma ascendente, por ejemplo
con el `checker` de referencia proporcionado por 42:

```sh
$ ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG
OK
```

## Algoritmos implementados

Todas las estrategias generan únicamente instrucciones Push_swap (`sa`, `sb`,
`ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`); la complejidad se mide
en **número de operaciones Push_swap**, no en el coste teórico de un algoritmo
sobre arrays.

### 1. Simple — O(n²): *selection sort* (`--simple`, `selection_sort.c`)

Para cada vuelta busca, en `a`, el elemento cuyo coste total de rotación (hacia
`a` + hacia `b`) es menor (`find_best_move`/`cost_utils.c`), lo sube a la cima
con el camino más corto (`move_to_top`, eligiendo `ra`/`rra` o `rb`/`rrb` según
convenga) y lo empuja a `b`, que se mantiene en orden descendente para que al
final baste con rotarlo hasta su máximo y volcarlo a `a` con `pa`. Es O(n) por
elemento colocado, O(n²) en total: sencillo, correcto, pero poco eficiente para
entradas grandes.

### 2. Intermedio — O(n·√n): *chunk sort* (`--medium`, `chunk_sort.c`)

Divide `a` en `q ≈ √n` bloques (*chunks*) según el rango (rank) de cada valor.
Cada chunk se reparte entre `a` y `b`: la mitad superior del chunk se inserta al
frente de `b` y la inferior al fondo, de modo que, al terminar, cada chunk queda
ya ordenado dentro de `b` (`push_chunks`/`push_until_bound`). Después se
recomponen los `q` chunks de vuelta en `a`, del de valores más altos al más bajo
(`unload_chunk`), devolviendo primero la mitad superior de cada uno. Con
`q ≈ √n` chunks de tamaño `≈ √n`, cada elemento se mueve O(√n) veces: O(n·√n) en
total.

### 3. Complejo — O(n log n): *radix sort* (`--complex`, `radix_sort.c`)

Adaptación de un *LSD radix sort* al modelo de dos pilas. Primero normaliza los
valores de `a` a su rango `0..n-1` (`normalize`/`count_smaller`), para trabajar
con enteros no negativos de `⌈log₂ n⌉` bits como máximo. Para cada bit, de menos
a más significativo, recorre `a` una vez: si el bit vale 1 lo rota (`ra`, se
queda al fondo), si vale 0 lo pasa a `b` (`pb`); al acabar la pasada, vuelca `b`
sobre `a` con `pa` (`radix_pass`). Tras `⌈log₂ n⌉` pasadas de O(n) cada una, `a`
queda ordenado: O(n log n).

### 4. Adaptativo (`--adaptive`, por defecto) — selección por índice de desorden

Diseño propio que, en vez de aplicar siempre el mismo algoritmo, mide primero el
**índice de desorden** de `a` (ver más abajo) y elige el método interno con
mejor relación coste/beneficio para ese grado de desorden, antes de mover un
solo elemento:

| Tamaño / desorden          | Estrategia interna         | Complejidad   |
|----------------------------|-----------------------------|---------------|
| `size(a) ≤ 5`              | *small sort* (casos cerrados, ≤ 12 ops para 5 elementos) | O(1) |
| `desorden < 0.2`           | *bubble sort* adaptado (`bubble_sort.c`) | O(n) |
| `0.2 ≤ desorden < 0.5`     | *chunk sort* (igual que `--medium`)      | O(n·√n) |
| `desorden ≥ 0.5`           | *radix sort* (igual que `--complex`)     | O(n log n) |

**Justificación de los umbrales:**

- **`size(a) ≤ 5`** se resuelve con tablas de casos fijos (`sort_small.c`):
  para 5 elementos o menos el coste de cualquier algoritmo general es mayor que
  el de una solución cerrada, y el límite coincide con el caso clásico de
  Push_swap (≤ 5 ⇒ ≤ 12 operaciones).
- **`desorden < 0.2`**: con menos de 1 par invertido de cada 5, la entrada está
  casi ordenada y muy pocos elementos están desplazados de su posición final.
  Un *bubble sort* sin *wrap-around* converge en muy pocas pasadas completas
  cuando casi no hay inversiones, dando un coste efectivo O(n) en este régimen
  (pasadas ≈ O(1) · tamaño de pasada O(n)), muy por debajo de lo que costaría
  aplicar *chunk sort* o *radix sort* a una entrada que apenas lo necesita.
- **`0.2 ≤ desorden < 0.5`**: desorden moderado ya no converge en pocas pasadas
  de *bubble sort* (demasiadas inversiones dispersas), pero tampoco llega al
  caos que justificaría pagar las `⌈log₂ n⌉` pasadas completas de *radix sort*.
  *Chunk sort* reparte el coste de forma más uniforme (O(n·√n)) y se beneficia
  de que buena parte de cada bloque ya cae cerca de su posición final.
- **`desorden ≥ 0.5`**: a partir de la mitad de pares invertidos, la entrada se
  acerca al desorden máximo (el caso 1.0 es el orden exactamente invertido).
  Ahí ningún método basado en "aprovechar el orden parcial" compensa, y el
  coste fijo de O(n log n) de *radix sort*, independiente del desorden real,
  es la opción más predecible y barata.

Estos cortes (0.2 y 0.5) se fijaron de forma empírica con el modo `--bench`
sobre listas aleatorias de distintos tamaños, comparando el total de
operaciones de cada estrategia interna en cada rango de desorden y quedándonos
con la que, en promedio, generaba menos movimientos Push_swap en ese tramo.

### Índice de desorden

Se calcula **antes de cualquier movimiento** (`bench.c: compute_disorder`),
como la proporción de pares fuera de orden sobre el total de pares posibles:

```
mistakes = número de pares (i, j), i antes que j, con a[i] > a[j]
total_pairs = n·(n-1)/2
disorder = mistakes / total_pairs      // 0 si la lista está vacía o con 1 elemento
```

`0.0` significa `a` ya ordenado; `1.0`, el desorden máximo (orden exactamente
invertido); los valores intermedios indican orden parcial.

### Cotas de espacio y tiempo (modelo Push_swap)

| Estrategia       | Operaciones Push_swap | Memoria extra        |
|------------------|------------------------|-----------------------|
| *small sort*     | O(1) (≤ 12 para n ≤ 5) | O(1)                  |
| *bubble sort*    | O(n) en el régimen de bajo desorden (hasta O(n²) en el peor caso teórico) | O(1) |
| *selection sort* | O(n²)                  | O(n) (pila `b`)       |
| *chunk sort*     | O(n·√n)                | O(n) (ranks + pila `b`) |
| *radix sort*     | O(n log n)             | O(n) (array de ranks temporal) |
| *adaptativo*     | O(n) / O(n·√n) / O(n log n) según el desorden (ver tabla) | O(n) (pila `b` + estructuras auxiliares del método elegido) |

Todas las estrategias usan como mucho memoria auxiliar lineal en `n` (la propia
pila `b`, y en `chunk_sort`/`radix_sort` un `rank`/array temporal de tamaño `n`);
ninguna reserva memoria proporcional al número de operaciones generadas.

## Recursos

### Referencias

- [Big-O notation — Wikipedia](https://en.wikipedia.org/wiki/Big_O_notation)
- [Sorting algorithm — Wikipedia](https://en.wikipedia.org/wiki/Sorting_algorithm)
- [Radix sort — Wikipedia](https://en.wikipedia.org/wiki/Radix_sort)
- [Selection sort — Wikipedia](https://en.wikipedia.org/wiki/Selection_sort)
- [Bubble sort — Wikipedia](https://en.wikipedia.org/wiki/Bubble_sort)
- Apuntes y debates del campus de 42 Madrid sobre estrategias clásicas de
  Push_swap (*turk algorithm*, ordenación por chunks/buckets).

### Uso de IA

Durante el desarrollo se ha usado IA (asistente de código) puntualmente para:

- Discutir y comparar enfoques de diseño para la estrategia adaptativa (qué
  umbrales de desorden probar, qué estructuras de datos usar) antes de
  implementarla, revisando y probando después cada propuesta con `--bench`.
- Ayudar a redactar y depurar la validación de argumentos (`arg_funcs/`),
  revisando y probando cada caso límite (enteros fuera de rango, duplicados,
  flags mal formados) manualmente antes de integrarlo.
- Revisar la redacción de comentarios/documentación del código y de este
  `README.md`.

Ningún bloque de código generado se ha incorporado sin que ambos integrantes lo
entendieran, probaran y pudieran explicarlo; las decisiones de diseño y los
umbrales finales se validaron ejecutando el programa con el modo `--bench`.

## Contribuciones

- **arozados**: validación y parseo de argumentos (`arg_funcs/`), gestión de
  errores, algoritmo *chunk sort* (intermedio, O(n·√n)) y su descarga
  (`chunk_sort_unload.c`), *bubble sort* (régimen de bajo desorden), modo
  `--bench` (recogida de métricas), integración de estrategias en `main`.
- **jcervera**: estructura de datos de la pila y utilidades (`lst_funcs/`,
  `cost_utils.c`, `move_utils.c`), algoritmo *selection sort* (simple, O(n²)),
  *radix sort* (complejo, O(n log n)), *sort_small* (casos de n ≤ 5), cálculo
  del índice de desorden y diseño de la estrategia adaptativa.

Ambos integrantes han revisado, probado y pueden explicar la totalidad del
código entregado, incluido el escrito principalmente por el otro.
