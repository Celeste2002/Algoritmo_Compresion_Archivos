# Algoritmo de Compresión con Árboles AVL

Proyecto desarrollado en C++ que utiliza un árbol AVL para almacenar palabras de un archivo de texto, registrar sus posiciones, realizar búsquedas y serializar la estructura resultante.

## Descripción

El programa construye un árbol AVL a partir de palabras leídas desde un archivo de texto.  
Cada nodo almacena una palabra y sus posiciones dentro del texto, permitiendo:

- inserción balanceada
- búsqueda eficiente
- recorrido del árbol
- guardado y carga de la estructura en archivo

## Características principales

- Lectura de palabras desde archivo `.txt`
- Inserción en árbol AVL
- Registro de posiciones por palabra
- Búsqueda de palabras
- Recorrido preorden
- Exportación del árbol a `arbol_avl.txt`
- Recarga posterior del árbol desde archivo
