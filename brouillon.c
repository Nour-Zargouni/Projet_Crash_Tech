
void afficherTitreMenu() {

    printf("\033[1;35m");
    printf("\n");
    printf("==================================================\n");
    printf("                 ⚙️ MENU D'ANALYSE\n");
    printf("==================================================\n");
    printf("\033[0m");

    printf("\033[1;36m");
    printf("\n       Choisissez les statistiques a consulter !\n");
    printf("\033[0m");
}


 Bienvenue dans CavitY TaskForce#

Il s'agit d'un jeu solo.

**Lancement du jeu :

-Pour pouvoir lancer le jeu il faudra au préalable installer SDL2 ainsi que SDL2_image et enfin SDL2_ttf.

-Une fois ces bibliothèques initialisées sur votre ordinateur, 
il suffira de s'introduire dans le fichier où se situe le "makefile" avec "cd ..." dans le terminal puis d'écrire make s'il n'existe pas déjà 		 d'executable (exe).
S'il y a effectivement un exe lors de la récupération du projet et que l'execution de ce dernier ne marche pas, il est possible qu'en recréer un nouveau peut être pertinant. 
Pour ce faire, il suffira d'écrire dans le terminal "make clean", puis de réecrire "make" pour réavoir un executable tout fraîs

-Il est possible qu'il y ait, dans le dossier, des fichiers qui s'appellent "save1.txt"/"save2.txt"/"save3.txt", il s'agit de sauvegardes. 
Il est possible de sauvegarder dans ce jeu, et si ces fichiers existent alors ces sauvegardes sont déjà utilisées. Il existe 3 sauvegardes, et si les trois sont présentes donc inutilisables et que vous souhaitez en utiliser une, vous pouvez supprimer directement dans le dossier le fichier de sauvegarde auquel vous avez besoin (ex : "save2.txt"). Le programme creait ces fichiers tout seul, et il est tout de même possible de sauvegarder par-dessus une sauvegarde déjà existante en l'écrasant.

**Comment jouer :

-une fois le jeu executé, vous arriverez dans le menu principal. Les touches seront normalement explicitées à l'écran, et vous pourrez soit lancer une nouvelle partie ou bien en charger une autre précédement sauvegardée. Si aucune sauvegarde n'est disponible, la touche sera grisé et pas disponible.
Remarque : il est impossible de cliquer sur les touches avec la souris, il faudra utiliser les touches du clavier

-Une fois dans le jeu, on utilise les flèche pour se déplacer, et la touche "E" pour pouvoir intéragir. Les intéractions sont explicité dans le cahier des charges du projet : https://cours.cyu.fr/pluginfile.php/338455/mod_folder/content/0/Projet_CavitY_Taskforce_2025_2026_v1.1.pdf?forcedownload=1

-Il est possible de sauvegarder à tout moment avec la touche "F1" pour placer la sauvegarde dans un fichier "save1.txt" et similairement pour les 2 autres avec les touches "F2" et "F3".

-Certaines intéraction comme prendre des objets coûtent de l'argent, le coût de ces derniers se retrouve dans les fichier "cout.txt"

-Enfin, il est possible de quitter le jeu en appuyant sur la croix en haut à droite 

-Le jeu s'arrête lorsque l'on a perdu, c'est à dire lorsque un patient s'en va furieux alors que 3 autres patients étaient encore présents, un écran de fin de jeu s'affiche et il est alors possible de revenir à l'écran principal en appuyant sur Echap afin de relancer une autre partie, ou bien on peut quitter le jeu en appuyant sur la croix en haut à droite. 

Bonne experience de jeu !
