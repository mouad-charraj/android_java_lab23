# lab23

Application Android en Java avec integration JNI pour executer un controle natif simple avant d'autoriser certaines fonctions.

## Difference avec lab22

Le `lab22` montrait surtout la communication entre Java et C++ avec JNI.

Le `lab23` reprend cette base et ajoute une verification defensive avant l'execution de certaines fonctions natives.

- `lab22` : JNI pour appeler et utiliser des fonctions natives
- `lab23` : JNI avec controle de contexte avant execution

L'interface reste simple et proche du laboratoire precedent. La difference principale est dans la logique de securite.

## Fonctionnement

`MainActivity` appelle `isDebugDetected()` depuis la bibliotheque native `native-lib`.

- si aucun signal suspect n'est detecte, l'application affiche le message JNI et le resultat du factoriel
- si un environnement suspect est detecte, l'application limite l'acces aux fonctions natives

## Controle natif

Le code C++ applique deux verifications :

- un controle via `ptrace`
- une lecture de `/proc/self/maps` pour rechercher quelques signatures connues

## Ce qui est protege

Ce laboratoire ne securise pas un compte utilisateur, un serveur ou des donnees reseau.

La protection porte ici sur l'execution de certaines fonctions JNI internes :

- `helloFromJNI()`
- `factorial(int n)`

Si un contexte suspect est detecte, l'application bloque logiquement ces traitements et adapte son affichage.

## Fonctions JNI

- `isDebugDetected()`
- `helloFromJNI()`
- `factorial(int n)`

## Fichiers principaux

- `app/src/main/java/com/example/jnidemo/MainActivity.java`
- `app/src/main/cpp/native-lib.cpp`
- `app/src/main/cpp/CMakeLists.txt`
- `app/src/main/res/layout/activity_main.xml`

## Resultat attendu

- `Etat securite : OK` en execution normale
- affichage des fonctions JNI si aucun signal suspect n'est releve
- limitation des fonctions natives si un contexte suspect est detecte




https://github.com/user-attachments/assets/8bf4f97b-05d7-41e7-b9fb-c72468f1bbbf

