NanterAssist
Assistant interactif pour les étudiants de l’Université Paris Nanterre
NanterAssist permet de répondre aux questions sur la faculté (événements, inscriptions, bâtiments, services) et propose un plan ASCII pour visualiser le campus et calculer des itinéraires.
Contenu du projet
NanterAssist_project/
├─ NanterAssist.c           # Code C principal du chatbot
├─ NanterAssist.c.save      # Sauvegarde du code C
├─ NanterAssist             # Exécutable compilé (après compilation)
├─ server.py                # Serveur Flask pour l’interface web
├─ appel_ia.py              # Script Python pour interagir avec l’API Mistral
├─ crawl_nanterre.py        # Script pour extraire les infos du site de Nanterre
├─ nanterre_corpus.txt      # Corpus de données utilisé par le chatbot
├─ web/
│  └─ index.html            # Interface web
└─ README.md
Prérequis
Python 3.12 ou supérieur
Flask : pip install flask
BeautifulSoup4 : pip install beautifulsoup4 (si tu veux relancer le crawl)
gcc (compilateur C) pour générer l’exécutable
Connexion internet pour interroger l’API Mistral
Étapes d’installation et d’exécution
1️⃣ Compiler le code C (chatbot)
Depuis le dossier du projet :
gcc -o NanterAssist NanterAssist.c
Cette commande génère l’exécutable NanterAssist.
Vérifie qu’il existe bien dans le dossier après compilation :
ls -l NanterAssist
2️⃣ Lancer le serveur Flask
Le serveur Flask sert à afficher l’interface web et envoyer les requêtes au chatbot via Python.
python3 server.py
Le serveur démarre et l’adresse locale s’affiche :
Running on http://127.0.0.1:5000
Ouvre cette URL dans ton navigateur pour accéder à l’interface.
3️⃣ Utiliser le chatbot via l’interface web
Poser une question sur la faculté :
Exemple : Quels sont les événements à venir à Nanterre ?
Afficher le plan ASCII du campus :
Saisir la commande correspondante ou demander : Afficher le plan du campus.
Demander un itinéraire :
Exemple : Comment aller de [Bâtiment A] à [Bâtiment B] ?
(fonctionnalité du plan ASCII et calcul de chemin, si implémentée)
Tester le code C directement (optionnel)
Tu peux tester le chatbot C depuis le terminal :
./NanterAssist
Le programme interagit directement via le terminal.
Les entrées sont traitées et les réponses affichées selon la logique du C.
Mise à jour du corpus
Si tu souhaites extraire de nouvelles informations depuis le site de Nanterre :
python3 crawl_nanterre.py
Les données seront enregistrées dans nanterre_corpus.txt.
Le chatbot pourra alors utiliser ce fichier mis à jour pour répondre aux questions.
Dépôt GitHub
Le projet est disponible sur GitHub :
https://github.com/IsaacTar/NanterAssist
Notes et conseils
L’exécutable C doit être compilé avant de lancer le serveur Flask.
Vérifie que appel_ia.py et server.py pointent vers le bon chemin de l’exécutable C.
Pour toute modification du plan ASCII, mets à jour le fichier directement dans le code C (plan_ascii).
