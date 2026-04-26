# JNIDemo Mouad

Ce projet est un mini laboratoire Android en Java + C++ avec JNI.

## Idee du projet

L'application montre comment Java peut appeler du code natif C++ dans Android.  
Le but est de comprendre le lien entre:

- Android SDK
- NDK
- CMake
- JNI

## Ce que fait l'application

L'activite principale appelle quatre fonctions natives:

1. `helloFromJNI()` pour recevoir un message depuis le C++
2. `factorial(int n)` pour calculer un factoriel dans le code natif
3. `reverseString(String s)` pour inverser une chaine Java cote C++
4. `sumArray(int[] values)` pour additionner un tableau d'entiers dans le natif

## Structure simple

- `app/src/main/java/com/example/jnidemo/MainActivity.java`
  contient les declarations `native` et l'affichage des resultats
- `app/src/main/cpp/native-lib.cpp`
  contient les implementations JNI
- `app/src/main/cpp/CMakeLists.txt`
  decrit la compilation de la bibliotheque partagee

## Rappel important

Le chargement natif se fait avec:

```java
System.loadLibrary("native-lib");
```

Le nom doit correspondre a la bibliotheque compilee par CMake.

## Resultats attendus

- message Hello depuis le C++
- factoriel de 10
- chaine inversee
- somme d'un tableau

## Points JNI utiles

- `JNIEnv*` permet d'utiliser les fonctions JNI
- `GetStringUTFChars` et `ReleaseStringUTFChars` servent pour les `String`
- `GetIntArrayElements` et `ReleaseIntArrayElements` servent pour les tableaux
- une mauvaise signature JNI peut provoquer `UnsatisfiedLinkError`



