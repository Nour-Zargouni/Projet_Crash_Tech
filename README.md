Bienvenue dans le programme Crash Tech 🚗 

Ce programme permet de consulter différentes statistiques sur les accidents de la route qui ont lieu en France entre 2005 et 2024.
Pour cela, le programme utilise un fichier contenant les données des accidents, et permet de les trier et de les analyser afin d'obtenir différentes informations sur les années, les victimes et les véhicules impliqués.

Le programme est composé de trois modes différents: YEAR_AGE, AGE_DATA et CRASH_DATA.


Le projet utilise un Makefile permettant de compiler automatiquement tous les fichiers du programme. 
Pour pouvoir lancer le programme, il faut tout d'abord ouvrir un terminal et se déplacer dans le dossier du projet à l'aide de la commande cd ...
Une fois dans le dossier du projet, il suffit d'écrire la commande "make".
Cette commande permet de compiler les différents fichiers du programmes et de créer un exécutable nommé "exec".
Si un exécutable existe déjà et que son lancement ne fonctionne pas correctement, il est possible de supprimer les fichiers créés lors de la compilation en utilisant la commande "make clean".
Il suffire ensuite de réécrire make pour créer un nouvel exécutable

Pour lancer le programme, il faut entrer dans le terminal le mode que l'on souhaite utilisé ainsi que le fichier CSV contenant le données des accidents. Il faut utiliser la commande "./exec MODE fichier.csv".
Une fois le programme lancé, il suffit de suivre les indications affichées dans le terminal.


Le mode YEAR_DATA permet de consulter les statistiques des accidents en fonction de l'année, une fois le programme lancé, un menu permet de choisir l'année que l'on souhaite consulter entre 2005 et 2024. Pour chaque année, le programme affiche le nombre total d'accidents ainsi que le nombre indemnes, décédées, blessés graves et blessés légers. Il est possible de consulter plusieurs années à la suite.

Le mode AGE_DATA permet de consulter différentes statistiques sur les victimes en fonction de leur âge. Une fois le programme lancé, il est possible de choisir les statistiques que l'on souhaite consulter. on peut notamment observer la répartition des victimes selon leur genre ou selon leur type (conducteur, passager, piéton), on peut également ajouter des filtres pour ne consulter qu'un genre ou qu'un type de victime ou bien on peut consulter les résultats sous forme de pyramide des âges ou encore consulter les statistiques en regroupant les personnes par tranche d'âge. (Par exemple il est possible de rechercher uniquement les femmes piétonnes et d'observer leur répartition selon leur âge). Il est possible de revenir au menu pour effectuer une autre recherche.

Le mode CRASH_DATA permet de rechercher un accident précis afin d'obtenir les informations qui lui sont associés. Le programme demande à l'utilisateur de rentrer l'année de l'accident ainsi que son identifiant (collision_id). Si l'accident est trouvé, le programme affiche la liste des véhicules impliqués dans l'accident, le type de trajet effectué par chaque véhicule, les victimes associées à chaque véhicule, l'âge et le genre des victimes ainsi que la gravité des blessures des victimes. Si aucun accident ne correspond à la recherche, un message d'erreur s'affiche pour prévenir l'utilisateur.

Bonne utilisation du programme Crash Tech ! 🚗🚗🚗

