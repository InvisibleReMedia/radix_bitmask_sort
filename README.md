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

Si j'ai la liste [1,2,3] alors mon code est : 1^1, 2^2, 3^3 où les puissances sont simplement l'index des cases, en commençant par l'indice 1.
