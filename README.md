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

Et, tant qu'il y a des nombres dans la liste on a un produit de nombres élevés à la puissance du ième indice.

Maintenant que j'ai défini une méthode de conversion, j'imagine que le nombre va être très grand mais cela n'est pas grave. On peut maintenant traiter informatiquement des nombres gigantesques sans difficulté.

Ce que j'attends, c'est de pouvoir trier une liste donnée non triée, la convertir en ce code et la comparer avec un code tel que la liste est déjà triée.

Si le code de la liste donnée correspond au code de la liste triée alors je n'ai pas besoin de calculer quoique ce soit; ma liste est déjà triée.

Si le code de la liste donnée ne correspond pas à celui d'une liste triée, c'est là qu'il y a peut-être moyen de trouver le code qui correspond à la liste.

# Interpolation de Lagrange

Si l'on suppose que l'on a les codes de toutes les listes telles que la longueur de la liste et le plus grand nombre dans cette liste est connu et fixé alors
on pourrait produire un algorithme d'apprentissage qui permet de construire une fonction mathématique **en calculant la différence entre le code de la liste d'entrée et le code de la liste triée**.

Ainsi, on aurait une fonction mathématique avec un grand nombre de racines qui donnerait toutes les listes triées possibles dans une limite (n, p) où n est le nombre d'éléments de la liste et
p le plus grand nombre entier dans les listes possibles.

Ainsi, avec une méthode numérique, on peut retrouver la racine (la valeur numérique du code de la liste triée) en partant du code de notre liste d'entrée qui est non triée.

Mais, cela signifie qu'on a bien un polynôme mais s'il y a z racines dans ce polynôme alors cela ne peut pas être une autre racine et donc cela ne fonctionne pas pour une liste plus grande car il faut tout recalculer.

Donc, est-ce que l'interpolation de Lagrange est justifiée ?

# Utiliser Lagrange pour trier n'est pas nécessaire

En effet, on peut tout à fait utiliser **une table de hachage** pour ranger tous les codes et les associer avec le code de la liste triée. Et, donc, l'interpolation mathématique n'est plus nécessaire.

Mais, comment cette table de hachage fonctionnerait ? et comment l'algorithme trouverait la liste triée ?

