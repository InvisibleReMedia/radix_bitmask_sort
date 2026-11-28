# radix_bitmask_sort
In this article, we'll explore how to sort chunks in O(n). We'll start by rethinking the basics of sorting through mathematics and algorithms.

Note : This README is written in French. You can easily translate it into your own language using your browser's built-in translator.


# Introduction
Dans cet article, je vais présenter le déroulement d'un processus intellectuel de recherche d'une solution de tri sur des nombres entiers positifs pour finir par retrouver l'algorithme **radix_bitmask_sort**.


# Trier des éléments très rapidement
Je suis d'accord que l'algorithme **Radix Sort** permet de trier en **O(n)** une liste de nombres entiers.

Mais, que se passe-t-il quand il ne s'agit pas d'entiers, mais de données plus complexes ?
Comme par exemple, les chaînes ou les nombres à virgules ?

De plus, dans notre univers actuel, on a peu de bas niveau; il semble que le bas niveau soit réservé à des langages plus pointus.
Qu'à cela ne tienne, on peut tout à fait envisager et imaginer des méthodes de tri rapides voire plus rapide.

On dit qu'un tri est au mieux d'ordre O(n * log n) et que l'on ne peut pas faire mieux sinon on loupe des possibilités.

Alors, en fait, cela dépend si l'on utilise de la mémoire ou pas car les algorithmes de tris comme le **Heap Sort** n'utilisent pas de mémoire mais simplement des permutations.

Donc, si on utilise de la mémoire, on peut peut-être trier plus vite une liste d'éléments d'entiers positifs.

Partant de cette idée, on a besoin du **code de Gödel** pour obtenir une forme condensée de la liste.

# Le code de Gödel

C'est un code qui peut être de forme différente, organisé comme on veut mais le point intéressant est que l'on calcule des puissances de nombres.

S'inspirant de cette définition, je définis ma liste par une forme condensée traduite par:

Si j'ai la liste [1,2,3] alors mon code est : 1^1, 2^2, 3^3 où les puissances sont simplement l'index des cases, en commençant par l'indice 1. Alors, ce n'est pas tout à fait exact parce qu'il peut y avoir des collisions parce que les exposants ne sont pas des nombres premiers.

Et, tant qu'il y a des nombres dans la liste on a un produit de nombres élevés à la puissance du ième indice.

Maintenant que j'ai défini une méthode de conversion, j'imagine que le nombre va être très grand mais cela n'est pas grave. On peut maintenant traiter informatiquement des nombres gigantesques sans difficulté.

Ce que j'attends, c'est de pouvoir trier une liste donnée non triée, la convertir en ce code et la comparer avec un code tel que la liste est déjà triée.

Si le code de la liste donnée correspond au code de la liste triée alors je n'ai pas besoin de calculer quoique ce soit; ma liste est déjà triée.

Si le code de la liste donnée ne correspond pas à celui d'une liste triée, c'est là qu'il y a peut-être moyen de trouver le code qui correspond à la liste triée.

# Interpolation de Lagrange

Si l'on suppose que l'on a les codes de toutes les listes telles que la longueur de la liste et le plus grand nombre dans cette liste sont connus et fixés alors
on pourrait produire un algorithme d'apprentissage qui permet de construire une fonction mathématique **en calculant la différence entre le code de la liste d'entrée et le code de la liste triée**.

Ainsi, on aurait une fonction mathématique avec un grand nombre de racines qui donnerait toutes les listes triées possibles dans une limite (n, p) où n est le nombre d'éléments de la liste et
p le plus grand nombre entier dans les listes possibles.

Ainsi, avec une méthode numérique, on peut retrouver la racine (la valeur numérique du code de la liste triée) en partant du code de notre liste d'entrée qui est non triée.

Mais, cela signifie qu'on a bien un polynôme mais s'il y a z racines dans ce polynôme alors cela ne peut pas être une autre racine et donc cela ne fonctionne pas pour une liste plus grande car il faut tout recalculer.

Donc, est-ce que l'interpolation de Lagrange est justifiée ?

# Utiliser Lagrange pour trier n'est pas nécessaire

En effet, on peut tout à fait utiliser **une table de hachage** pour ranger tous les codes et les associer avec le code de la liste triée. Et, donc, l'interpolation mathématique n'est plus nécessaire.

Mais, comment cette table de hachage fonctionnerait ? et comment l'algorithme trouverait la liste triée ?

# Structure de données de groupes

En fait, notre code de la liste triée est le plus grand nombre de toutes les listes non triées.

Et, on a donc un encadrement où le plus petit code est la liste inversée et le plus grand le code de la liste triée.

Cette structure de données est la **table de hachage géométrique structurée par classes d'inversion (le graphe de Cayley du groupe symétrique S_n, aussi appelé le permutaèdre).**

## Exemple:

La liste [ 5, 6, 7 ] est triée. Son code est donc : 5^1 * 6^2 * 7^3.

C'est la plus grande puissance avec le nombre le plus grand qui augmente au maximum le nombre obtenu.

Si la liste n'est pas triée, son code est forcément plus petit.

De plus, le plus petit code est celui de la liste renversée : [ 7, 6, 5 ] = 7^1 * 6^2 * 5^3

Donc, on a déjà un encadrement intéressant car dans ce cas, dès que l'on a trouvé que le code de la liste d'entrée est dans cet encadrement alors on a trouvé la liste triée.

Enfin, le nombre juste plus petit que le code de la liste triée est exactement la même liste que celle triée mais juste avec les deux derniers éléments permutés : [ 5, 7, 6 ]

# Counting Sort arborescent avec liste des groupes d'appartenance

On a deux parties : la construction de départ qui crée la structure de données arborescente et ensuite le traitement de parcours de cette structure pour trouver la liste triée.

La construction de l'arbre est comme un **Counting Sort** et on a donc une liste de p nombres croissants puis ensuite un arbre avec p-1 nombres croissants et ainsi de suite. Le nombre de noeuds est d'ordre polynomial.

Mais, c'est un arbre et sur chaque noeud on construit quels sont les groupes qui sont possibles sur chaque noeud.

Quand on parcourt la liste alors on avance dans l'arbre et dès que l'on n'a plus qu'un seul groupe alors ce groupe et son code est effectivement la liste triée.

## Propriétés

On a un nombre d'éléments dans la liste qui vaut n. On a un nombre entier maximum qui correspond au plus grand nombre possible dans la liste : p.

- Si n = p alors on n'a besoin de rien faire car on a la liste triée en O(1)
- Si n > p alors c'est impossible ou bien il y a des doublons
- Si n < p alors
  - on parcourt l'arbre et dès qu'on ne trouve plus qu'un seul groupe, on a fini.

Donc, le parcourt va être au pire d'ordre O(n) ou moins.

## Exemple

Si la liste d'entrée est [ 2,4,1,3 ] mais que n = 4 et p = 4 alors la liste est de toute façon [ 1, 2, 3, 4 ] et il n'y a rien à calculer.

Si la liste d'entrée est [ 1, 3, 5, 2, 4 ] mais que n = 3 et p = 5 alors dans ce cas, la liste triée est bien [ 1, 2, 3, 4, 5 ].

Si la liste d'entrée est [ 7, 9, 8, 10 ] et que n = 4 et p = 10 alors comme le premier élément ici est 7 il n'y a pas d'autre groupe possible et la liste triée est [ 7, 8, 9, 10 ].

Les autres possibilités sont d'aller jusqu'à n ou moins.

# Il y a un truc...

On n'a pas besoin de connaitre le nombre d'éléments n de la liste. On a juste le nombre p qui est le nombre le plus grand dans la liste.

Puisque l'on construit tout l'arbre en entier de p à 1, on a bien toutes les possibilités et si la liste est plus grande que p alors c'est impossible.

Si la taille de la liste est exactement égale à p alors c'est forcément la liste triée [ 1, ...., p ].

Mais, alors ? il n'y a plus qu'un seul groupe : celui de la liste triée avec p éléments.

# Et si la liste est plus petite ?

Si la liste est plus petite alors il n'y a pas tous les éléments de notre liste triée. Il faut donc finalement piocher.

Ben, non, on ne va pas piocher. On va stocker un bitmask sur chaque élément de la liste triée et allumer ce bitmask quand la liste comporte le nombre.

# L'un des algorithmes les plus célèbres et les plus rapides de l'informatique

Il s'agit du **Bit Vector Sort** (ou tri par vecteur de bits / Bitmap Sort), un grand classique célèbre popularisé notamment par **Jon Bentley** dans son livre **Programming Pearls**.

# L'algorithme final : du Bit-Vector Sort au `radix_bitmask_sort` (p = 256)

Il n'y a plus d'arbre dans cet algorithme. Le seul élément qui compte est un **vecteur de bits (`bitmask`)** représentant l'univers des valeurs possibles de `0` à `p - 1` :
1. Chaque élément rencontré allume simplement son bit de position (`mask |= 1ULL << x`).
2. Un balayage séquentiel des bits à `1` (accéléré au niveau matériel par l'instruction `std::countr_zero` en C++20) restitue immédiatement la liste triée, sans aucune comparaison entre éléments.

### Passage à l'échelle en C++20 : $p = 256$ et tri générique par projection

Pour trier des **chaînes de caractères**, des **nombres à virgule**, des **entiers 64 bits** ou des **objets métiers complexes** (avec doublons possibles), on fixe $p = 256$ (un octet) et on itère cette passe octet par octet :
* **Un masque d'activité (`std::array<std::uint64_t, 4>` = 32 octets) :** Permettant de stocker chaque 256 possibilités de la liste triée et s'assure de le garder dans le cache L1.
* **Un tableau de compteurs (`std::array<std::uint32_t, 257>` = 4 Go) :** Gère un nombre illimité de doublons sans avoir besoin d'une matrice de $256 \times 256$ bits.
* **Une projection générique (`key_extractor`) :** En C++20, chaque objet sait exposer lui-même son $i$-ème octet à trier. L'algorithme partitionne la sous-liste, s'arrête dès qu'un sous-groupe contient $\le 1$ élément, et incrémente l'index uniquement sur les sous-listes restantes. Cela permet alors de trier des nombres entiers positifs de plus d'un octet ou bien des chaînes de caractères ainsi que des structures de données qui contiennent ces types de données simples.


# Mise à jour

Le tableau de compteurs ne suffit pas, il faut empiler les objets partiellement égaux côte à côte ou bien conserver l'index de leur position pour construire la liste triée avec les doublons.




