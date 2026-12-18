# Projet RISC-V CS351

Auteurs : DEHAUDT Rémi et GOUIN Hélios

## Rendu 1

* Cochez (en remplaçant `[ ]` par `[x]`) si vous avez :
  - [x] Vérifié que `make test` se plaint sur le nombre d'instructions et pas
      sur l'existence des fichiers de sortie.
  - [x] Vu sur Chamilo que les soumissions se font avec `make tar`


## Rendu 2

(Une dizaine de lignes devrait suffire à chaque fois)

* Comment avez-vous choisi de programmer l'analyse de texte (dont la lecture
des opérandes entières) ? Comment identifiez-vous les noms de registres, des noms "jolis", des entiers ?

Nous avons choisi d'analyser le texte ligne par ligne à l'aide de getline(). Afin de lire plus facilement les lignes, nous avons choisi de retirer la ponctuation ( "," "(" ")" ) à l'aide de notre fonction remove_ponct(). On récupère ensuite le nom de l'instruction avec recup_instruction_name(), sachant que le nom de l'instruction se trouve au début de cette dernière. On en déduit alors le type de l'instruction, et grâce à ce dernier, nous savons combien de registres nous devons récupérer.

* Avez-vous vu des motifs récurrents émerger ? Avez-vous "factorisé" ces motifs
pour éviter de les répéter ? Si non, serait-ce difficile ?

Toutes les instructions de même type peuvent être factorisées en une seule fonction les encodant, nous l'avons fait avec nos fonctions X-instruction, ou X est le type de l'instruction.
Notre encodage des types d'instruction se basait sur l'opcode, qui ne change pas pour des instructions de même type, sauf pour le type I. En effet, l'instruction "ld" a pour opcode 0000011, tandis que "addi" à pour opcode 0010011. Nous avons donc décidé de créer un type Y fictif pour encoder les instructions commencant par addi, et on garde le type I pour ld. Ce type Y est le type I ou seul l'opcode diffère. De cette façon, on ne change pas la structure de nos fonctions, et on a bien seulement un opcode par type d'instruction.

* Comment avez-vous procédé pour écrire les tests ? Étes-vous confiant·e·s que
toutes les instructions gérées et tous les types d'arguments sont couverts ?

Nous avons utilisé le add-simple.s fourni et créé d'autres tests, le fichier test1.s contient tous types d'instruction et est correctement assemblé. Le fichier test2.s teste une vraie fonction que nous avons écrite

* Quelle a été votre expérience avec l'utilisation et la compréhension de la
documentation fournie sur l'encodage des instructions RISC-V ?

La documentation nous a permis d'encoder les instructions correctement en tenant compte des particularités des valeurs immédiates, de la position des registres et de leur nom. Cela nous a servi a connaître les champs funct3 et funct7 et l'opcode de chaque type d'instruction. Cette documentation est complète et permet de réaliser convenablement l'assemblage.

* Cochez (en remplaçant `[ ]` par `[x]`) si vous avez :
  - [x] Implémenté la traduction pour toutes les instructions de la documentation
  - [x] Pris en compte les cas particuliers comme les valeurs immédiates négatives et le bit manquant dans l'encodage de `jal`
  - [ ] Écrit du code de gestion d'erreur pour que le programme ait une réaction propre si le code assembleur est invalide _(pas demandé par le sujet)_


## Rendu 3

Questions à remplir _avant_ de programmer l'émulateur (10 lignes sont conseillées à chaque fois pour bien y réfléchir) :

* Listez tous les éléments matériels auxquels vous pouvez penser dont l'émulateur doit reproduire le comportement, et déduisez-en une liste de toutes les tâches individuelles de l'émulateur.

- L'émulateur doit reproduire le comportement de la mémoire dans laquelle on fera des lectures/écritures de 8 octets via les instructions ld et sw et des lectures et écritures pour le chargement et la lecture des instructions.
- Le processeur qui décode et exécute des instructions.

L'émulateur doit écrire chaque instruction au début de la mémoire, et on écrit sur 8 octets les instructions dans l'ordre dans lequel elles doivent être exécutées. 
Puis on exécute chaque instruction ligne par ligne.

* Quelle fonction de la bibliothèque standard pouvez-vous utiliser pour lire les valeurs listées dans le fichier `.hex` sans vous casser la tête ? (Indice : ces valeurs ont été écrites avec `fprintf()`.)

On va lire dans le fichier .hex à l'aide de la fonction fscanf() utilisée avec le format %16lx. 

* Décrivez comment vous allez répartir les tâches de l'émulateur en différents fichiers, ou ne pas les répartir et tout faire dans le même fichier. Expliquez les avantages de votre choix.

On va créer un fichier qui lit le fichier .hex et écrit dans la mémoire, et un deuxième fichier qui sera chargé d'exécuter les instructions une par une et écrit la valeur de chaque registre. On va donc séparer la phase de lecture des fichiers et écriture dans la mémoire à la phase d'éxecution.

Questions à remplir _après_ avoir programmé l'émulateur :

* Aviez-vous réussi à lister toutes les tâches dans la première question ? Rétrospectivement, y a-t-il des tâches dont vous aviez sous-estimé ou sur-estimé la complexité ?

Nous avons réussi à faire les lectures/écritures des instructions dans la mémoire puis à les exécuter et écrire les résultats dans un tableau contenant les registres. Les tachês dont la complexité etaient sous estimée est la gestion de la pile dans la mémoire, car notre mémoire est composée de blocs de 8 octets donc notre sp devait être divisé par 8 à chaque fois.

* Avez-vous compris le fonctionnement de chaque instruction à partir de la
documentation fournie ? Si non, quels sont les points obscurs ?

Oui, nous avons simplement voulu aller parfois trop vite donc nous avons perdu du temps avant de nous rendre compte des détails manquants, par exemple avec M[rs1+imm] = rs2. Dans notre code, rs1 et rs2 sont des indices qui servent la indiquer la position des registres rs1 et rs2 dans tab_registres[][]. 

* Quels exemples de programmes avez-vous choisi pour tester le calcul ? Les
comparaisons et sauts ? La mémoire ?

Nous avons un programme qui réalise itérativement une multiplication afin de tester des boucles, un programme mettant en jeu les instructions load et store avec un système d'empilement puis de dépilement. Le fichier test-fonction.s teste simplement des instructions aléatoires. Le programme use_jal.s teste simplement l'instruction jal avec le registre ra, ainsi que la sauvegarde de l'adresse de retour en pile préalablement à l'éxecution d'un sous programme.

* Reste-t-il des bugs que vous avez découverts et pas corrigés ?

Non, toutes les instructions marchent, même si les immediate sont négatifs.

* D'autres remarques sur votre programme ?

Voici la liste des remarques dont nous souhaitons faire part:

- Afin de savoir quel registre afficher dans le fichier .state, nous avons ajouté un "bit d'utilisation" dans tab_registres[x][1] qui passe à 1 lorsque le registre est modifié, d'où le fait que tab_registres soit un tableau de tableaux d'entiers sur 64 bits.

- La mémoire est composée de blocs de 8 octets, donc le stack pointer sp doit être divisé par 8 pour désigner la ligne de mémore.En effet, sp prend une valeur en octets.

* Cochez (en remplaçant `[ ]` par `[x]`) si vous avez :**
  - [x] Implémenté l'émulation de toutes les instructions gérées par le rendu 2.
  - [x] Implémenté l'émulation de toutes les instructions.
  - [x] Tous vos tests qui passent.
  - [x] Vérifié que vos tests couvrent toutes les instructions émulées.
  - [x] Testé les cas particuliers : valeurs négatives, overflows...
  - [ ] Testé les cas d'erreur : division par zéro, sauts invalides... _(pas demandé par le sujet)_
  - [ ] Un port fonctionnel de DOOM pour votre émulateur.

* Des retours sur le projet en général ?

Le projet est intéressant et permet de nous familiariser avec l'assembleur et au comportement du processeur qui est "simulé". Il y a quelques problèmes suite au passage du type uint32_t au type int64_t a cause du caractère signé des entiers de type int64_t, notamment le fait de devoir faire des ET logiques pour évincer le signe pour les registres.
