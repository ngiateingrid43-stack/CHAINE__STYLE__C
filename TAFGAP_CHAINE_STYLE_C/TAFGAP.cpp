#include <iostream>
#include <stdbool.h>

// Prototypes des fonctions
size_t LongueurChaine(const char* chaine);
void CopierChaine(char* destination, const char* source);
void ConcatenerChaines(char* destination, const char* source);
char* TrouverCaractere(const char* chaine, char caractere);
size_t CompterOccurrences(const char* chaine, char caractere);
void CopierMemoire(void* destination, const void* source, size_t taille);
void InitialiserMemoire(void* zone, unsigned char valeur, size_t taille);
void ExtraireSousChaine(char* destination, const char* source, 
                       size_t debut, size_t longueur);
size_t DiviserChaine(const char* chaine, char separateur, 
                    char resultat[][100], size_t max_resultats);
int ComparerChaines(const char* chaine1, const char* chaine2);
void ConvertirMinuscules(char* chaine);
bool EstChaineNumerique(const char* chaine);

int main (int argc, char* argv[]) 
{

    std::cout << "=== TEST DES FONCTIONS DE MANIPULATION DE CHAINES STYLE C ===" << std::endl;
    std::cout << "Compilé avec C++ et CLang++" << std::endl << std::endl;
    
    // Test 1: Longueur de chaîne
    char message[] = "Bonjour le monde";
    std::cout << "1. Longueur de '" << message << "': " << LongueurChaine(message) << std::endl;
    
    // Test 2: Copie de chaîne
    char copie[50];
    CopierChaine(copie, message);
    std::cout << "2. Copie: '" << copie << "'" << std::endl;
    
    // Test 3: Concaténation
    char salutation[100] = "Hello ";
    ConcatenerChaines(salutation, "World!");
    std::cout << "3. Concaténation: '" << salutation << "'" << std::endl;
    
    // Test 4: Recherche de caractère
    char* position = TrouverCaractere(message, 'j');
    if (position != nullptr) {
        std::cout << "4. Caractère 'j' trouvé à la position: " << (position - message) << std::endl;
    } else {
        std::cout << "4. Caractère 'j' non trouvé" << std::endl;
    }
    
    // Test 5: Comptage d'occurrences
    std::cout << "5. Occurrences de 'o' dans '" << message << "': " 
              << CompterOccurrences(message, 'o') << std::endl;
    
    // Test 6: Extraction de sous-chaîne
    char sous_chaine[20];
    ExtraireSousChaine(sous_chaine, message, 3, 5);
    std::cout << "6. Sous-chaîne (pos 3, longueur 5): '" << sous_chaine << "'" << std::endl;
    
    // Test 7: Division de chaîne
    char phrase[] = "pomme,orange,banane,kiwi";
    char fruits[10][100];
    size_t nb_fruits = DiviserChaine(phrase, ',', fruits, 10);
    
    std::cout << "7. Division de '" << phrase << "':" << std::endl;
    for (size_t i = 0; i < nb_fruits; i++) {
        std::cout << "   [" << i << "] " << fruits[i] << std::endl;
    }
    
    // Test 8: Fonctions mémoire
    char zone1[10] = "ABCDEFGHI";
    char zone2[10];
    CopierMemoire(zone2, zone1, 5);
    zone2[5] = '\0';
    std::cout << "8. Copie mémoire (5 octets): '" << zone2 << "'" << std::endl;
    
    char zone3[10];
    InitialiserMemoire(zone3, 'X', 5);
    zone3[5] = '\0';
    std::cout << "9. Initialisation mémoire: '" << zone3 << "'" << std::endl;
    
    // Test 10: Comparaison de chaînes
    char chaineA[] = "apple";
    char chaineB[] = "banana";
    int resultat_comparaison = ComparerChaines(chaineA, chaineB);
    std::cout << "10. Comparaison '" << chaineA << "' vs '" << chaineB << "': " 
              << resultat_comparaison << std::endl;
    
    // Test 11: Conversion minuscules
    char mixte[] = "Hello World!";
    std::cout << "11. Avant conversion: '" << mixte << "'" << std::endl;
    ConvertirMinuscules(mixte);
    std::cout << "    Après conversion: '" << mixte << "'" << std::endl;
    
    // Test 12: Vérification numérique
    char numerique[] = "12345";
    char non_numerique[] = "12a45";
    std::cout << "12. '" << numerique << "' est numérique: " 
              << (EstChaineNumerique(numerique) ? "OUI" : "NON") << std::endl;
    std::cout << "    '" << non_numerique << "' est numérique: " 
              << (EstChaineNumerique(non_numerique) ? "OUI" : "NON") << std::endl;
    
    return 0;
}

/**
 * Calcule la longueur d'une chaîne de caractères style C
 * @param chaine: Pointeur vers la chaîne à mesurer (ne sera pas modifié grâce à const)
 * @return: Le nombre de caractères avant le caractère nul '\0'
 */
size_t LongueurChaine(const char* chaine) {

    // Declaration des variable indice de pointeur et compteur 
    int i = 0;
    int j = 0;

    // Boucle de decompte
    while (*(chaine + i++) != '\0') {
        j++;
    }

    return j;
}

/**
 * Copie une chaîne source dans une destination
 * @param destination: Pointeur vers la zone de destination
 * @param source: Pointeur vers la chaîne source (constante)
 * 
 * Copie tous les caractères de source vers destination
 * Ajoute automatiquement le '\0' à la fin
 * Suppose que destination a assez d'espace
 * Gère le chevauchement des zones mémoire
 */
void CopierChaine(char* destination, const char* source) {

    // À implémenter :
    
    int i = 0; 

    // 1. Tant que le caractère source n'est pas '\0'
    while (*(source + i) != '\0') {
        // 2. Copier le caractère source vers destination
        *(destination + i) = *(source + i);
        // 3. Avancer les deux pointeurs
        i++;
    }
    // 4. Ajouter '\0' à la fin de destination
    *(destination + i) = '\0';
}

/**
 * Concatène deux chaînes : ajoute source à la fin de destination
 * @param destination: Chaîne à laquelle on ajoute (sera modifiée)
 * @param source: Chaîne à ajouter (constante)
 * 
 * Trouve d'abord la fin de destination
 * Puis copie source à la suite
 * Ajoute le '\0' final
 * Suppose que destination a assez d'espace
 */
void ConcatenerChaines(char* destination, const char* source) {

    // À implémenter :
    
    int i = 0;
    int j = 0;

    // 1. Trouver la position du '\0' dans destination
    while (*(destination + i) != '\0') {
        i++;
    }
    // 2. À partir de cette position, copier source
    while (*(source + j) != '\0' ) {
        *(destination + i) = *(source + j); 
        j++;
        i++;
    }
    // 3. S'arrêter au '\0' de source et l'ajouter
    *(destination + ++i) = '\0';
}

/**
 * Recherche la première occurrence d'un caractère dans une chaîne
 * @param chaine: Chaîne dans laquelle chercher (constante)
 * @param caractere: Caractère à rechercher
 * @return: Pointeur vers la première occurrence, ou nullptr si non trouvé
 * 
 * Parcourt la chaîne jusqu'à trouver le caractère ou atteindre '\0'
 * Utilise l'arithmétique des pointeurs pour le parcours
 * Retourne nullptr si le caractère n'est pas trouvé
 */
char* TrouverCaractere(const char* chaine, char caractere) {

    // À implémenter :

    int i = 0;

    // 1. Tant que le caractère actuel n'est pas '\0'
    while (*(chaine + i) != '\0') {
        // 2. Si le caractère actuel correspond à celui recherché
        if (*(chaine + i) == caractere) {
            // 3. Retourner le pointeur vers cette position
            return (char*)(chaine + i) ;
        }
        i++;
    }
    // 4. Si non trouvé, retourner nullptr
    return nullptr;

}

/**
 * Compte le nombre d'occurrences d'un caractère dans une chaîne
 * @param chaine: Chaîne à analyser (constante)
 * @param caractere: Caractère à compter
 * @return: Nombre d'occurrences trouvées (size_t)
 * 
 * Parcourt toute la chaîne et incrémente un compteur à chaque match
 * Continue jusqu'au caractère nul
 * Compte toutes les occurrences, pas seulement la première
 */
size_t CompterOccurrences(const char* chaine, char caractere) {

    // À implémenter :
    // 1. Initialiser un compteur à 0
    int j = 0;
    int i = 0;
    // 2. Pour chaque caractère jusqu'au '\0'
    while (*(chaine + i) != '\0') {
        // 3. Si caractère correspond, incrémenter compteur
        if (*(chaine + i) == caractere) {
            j++;
        }
        i++;
    }

    // 4. Retourner le compteur
    return j ;

}

/**
 * Copie un bloc mémoire d'une zone à une autre
 * @param destination: Pointeur vers la zone de destination
 * @param source: Pointeur vers la zone source (constante)
 * @param taille: Nombre d'octets à copier
 * 
 * Utilise des pointeurs de type unsigned char* pour copier octet par octet
 * Gère la copie même si les zones se chevauchent
 * Plus sûr que CopierChaine car utilise une taille explicite
 */
void CopierMemoire(void* destination, const void* source, size_t taille) {
    // À implémenter :

    // 1. Convertir les pointeurs en unsigned char*
    unsigned char* dest = static_cast<unsigned char*>(destination);
    const unsigned char* src = static_cast<const unsigned char*>(source);
    // 2. Pour chaque octet de 0 à taille-1
    for (size_t i = 0; i <= taille-1; i++) {
        // 3. Copier l'octet source vers destination
        // 4. Avancer les deux pointeurs
        dest[i] = src[i];
    }
}

/**
 * Extrait une portion d'une chaîne
 * @param destination: Buffer où stocker la sous-chaîne
 * @param source: Chaîne source (constante)
 * @param debut: Indice de départ de l'extraction
 * @param longueur: Nombre de caractères à extraire
 * * Vérifie que debut et longueur sont valides
 * Copie les caractères de [debut] à [debut+longueur-1]
 * Ajoute toujours le '\0' final
 * Tronque si on dépasse la fin de la source
 */
void ExtraireSousChaine(char* destination, const char* source, 
                       size_t debut, size_t longueur) {
    size_t i;
    size_t len_source = 0;

    // 1. Calculer la longueur de la source (pour la validation)
    while (source[len_source] != '\0') {
        len_source++;
    }

    // 2. Vérifier si l'indice de départ est valide
    if (debut >= len_source) {
        // Le départ est hors limites, la sous-chaîne est vide.
        destination[0] = '\0';
        return;
    }

    // Déterminer la longueur réelle à copier (troncation)
    // Elle est limitée par longueur et par la fin de source
    // (len_source - debut) est le nombre de caractères restants
    size_t len_a_copier = longueur;
    if (debut + len_a_copier > len_source) {
        len_a_copier = len_source - debut;
    }

    // 3. Copier les caractères
    for (i = 0; i < len_a_copier; ++i) {
        // Copier source[debut+i] vers destination[i]
        destination[i] = source[debut + i];
    }

    // 4. Ajouter le '\0' final
    destination[len_a_copier] = '\0';
}

/**
 * Divise une chaîne en sous-chaînes selon un séparateur
 * @param chaine: Chaîne à diviser (constante)
 * @param separateur: Caractère séparateur
 * @param resultat: Tableau 2D pour stocker les résultats
 * @param max_resultats: Taille maximale du tableau résultat
 * @return: Nombre de sous-chaînes extraites
 * * Parcourt la chaîne et découpe à chaque séparateur
 * Ignore les séparateurs consécutifs
 * Stocke chaque partie dans le tableau résultat
 * Retourne le nombre réel de sous-chaînes trouvées
 */
size_t DiviserChaine(const char* chaine, char separateur, 
                    char resultat[][100], size_t max_resultats) {
    // 1. Initialiser compteur_resultats = 0, index_courant = 0
    size_t compteur_resultats = 0;
    size_t index_chaine = 0;
    size_t index_courant = 0; // Index dans la sous-chaîne resultat[compteur_resultats]
    
    // Déterminer la taille max d'une sous-chaîne (100 - 1 pour '\0')
    const size_t MAX_SOUS_CHAINE = 99; 

    // Ignorer les séparateurs initiaux
    while (chaine[index_chaine] == separateur && chaine[index_chaine] != '\0') {
        index_chaine++;
    }

    // 2. Pour chaque caractère de chaine jusqu'au '\0'
    while (chaine[index_chaine] != '\0' && compteur_resultats < max_resultats) {
        
        if (chaine[index_chaine] == separateur) {
            // 3. Si caractère = séparateur
            
            // Si une sous-chaîne a été construite (non vide), on la termine et on passe à la suivante
            if (index_courant > 0) {
                // 4. Copier la sous-chaîne dans resultat[compteur_resultats] et l'ajouter
                resultat[compteur_resultats][index_courant] = '\0'; // Terminer la sous-chaîne
                compteur_resultats++;

                // Vérifier si max_resultats est atteint après incrémentation
                if (compteur_resultats >= max_resultats) {
                    break; // Arrêter si le tableau est plein
                }
                
                // 6. Réinitialiser index_courant
                index_courant = 0;
            }
            
            // 5. Ignorer les séparateurs consécutifs
            while (chaine[index_chaine] == separateur && chaine[index_chaine] != '\0') {
                index_chaine++;
            }
            // Ne pas avancer index_chaine à la fin de la boucle for, c'est fait ici
            continue; 
            
        } else {
            // 7. Sinon ajouter le caractère à la sous-chaîne courante
            if (index_courant < MAX_SOUS_CHAINE) {
                resultat[compteur_resultats][index_courant] = chaine[index_chaine];
                index_courant++;
            }
            // Si la sous-chaîne est déjà à sa taille max, on ignore le caractère
        }
        
        index_chaine++;
    }

    // Gérer la dernière sous-chaîne (si elle n'est pas vide)
    if (index_courant > 0 && compteur_resultats < max_resultats) {
        // 4. Copier la sous-chaîne dans resultat[compteur_resultats] et l'ajouter
        resultat[compteur_resultats][index_courant] = '\0'; // Terminer la sous-chaîne
        compteur_resultats++;
    }
    
    // 8. Retourner compteur_resultats
    return compteur_resultats;
}


/**
 * Compare deux chaînes de caractères lexicographiquement
 * @param chaine1: Première chaîne à comparer (constante)
 * @param chaine2: Deuxième chaîne à comparer (constante)
 * @return: 
 * - 0 si les chaînes sont identiques
 * - <0 si chaine1 < chaine2 (dans l'ordre alphabétique)
 * - >0 si chaine1 > chaine2 (dans l'ordre alphabétique)
 * * Compare caractère par caractère jusqu'à trouver une différence
 * ou atteindre la fin d'une des chaînes
 * La comparaison est sensible à la casse
 */
int ComparerChaines(const char* chaine1, const char* chaine2) {
    size_t i = 0;

    // 1. Tant que chaine1 et chaine2 ne sont pas '\0'
    while (chaine1[i] != '\0' && chaine2[i] != '\0') {
        
        // 2. Si les caractères courants sont différents
        if (chaine1[i] != chaine2[i]) {
            // 3. Retourner la différence (chaine1 - chaine2)
            // La conversion implicite de char en int est utilisée ici.
            return (int)chaine1[i] - (int)chaine2[i];
        }
        
        i++;
    }

    // 4. Si fin des deux chaînes, retourner 0
    if (chaine1[i] == '\0' && chaine2[i] == '\0') {
        return 0;
    }
    
    // 5. Sinon retourner la différence de longueur (ou du caractère final)
    // Si chaine1 a atteint '\0' mais pas chaine2, chaine1 < chaine2 (résultat < 0)
    // Si chaine2 a atteint '\0' mais pas chaine1, chaine1 > chaine2 (résultat > 0)
    return (int)chaine1[i] - (int)chaine2[i]; 

}

/**
 * Remplit une zone mémoire avec une valeur spécifique
 * @param zone: Pointeur vers la zone à initialiser
 * @param valeur: Valeur à écrire dans chaque octet
 * @param taille: Nombre d'octets à initialiser
 * * Parcourt la zone octet par octet et écrit la valeur
 * Utile pour initialiser des tableaux ou structures
 * Peut être utilisé pour mettre des zéros ou d'autres valeurs
 */
void InitialiserMemoire(void* zone, unsigned char valeur, size_t taille) {
    // 1. Convertir zone en unsigned char* (car c'est le type qui représente un octet)
    unsigned char* ptr = (unsigned char*)zone;

    // 2. Pour chaque octet de 0 à taille-1
    for (size_t i = 0; i < taille; i++) {
        // 3. Écrire la valeur dans l'octet (ptr[i] est l'octet courant)
        ptr[i] = valeur;
        // La boucle s'occupe de l'avancement du pointeur (ptr[i] = ...). 
        // Si on utilisait une arithmétique de pointeur pure: *ptr = valeur; ptr++;
    }
}



/**
 * Convertit une chaîne en minuscules (modifie la chaîne originale)
 * @param chaine: Chaîne à convertir (sera modifiée)
 * * Parcourt la chaîne et convertit chaque majuscule en minuscule
 * Utilise la table ASCII : 'A'=65, 'a'=97 (différence de 32)
 * Laisse les caractères non-alphabétiques inchangés
 */
void ConvertirMinuscules(char* chaine) {
    size_t i = 0;

    // 1. Pour chaque caractère jusqu'au '\0'
    while (chaine[i] != '\0') {
        
        // 2. Si le caractère est entre 'A' et 'Z' (une majuscule ASCII)
        if (chaine[i] >= 'A' && chaine[i] <= 'Z') {
            // 3. Ajouter 32 pour le convertir en minuscule
            chaine[i] = chaine[i] + 32; 
        }
        
        // 4. Sinon le laisser inchangé (y compris les minuscules, les chiffres, et la ponctuation)
        i++;
    }
}


/**
 * Vérifie si une chaîne représente un nombre entier
 * @param chaine: Chaîne à vérifier (constante)
 * @return: true si la chaîne est numérique, false sinon
 * * Vérifie que chaque caractère est un chiffre ('0' à '9')
 * Accepte également un signe '-' au début
 * Rejette les nombres à virgule et autres caractères
 */
bool EstChaineNumerique(const char* chaine) {
    int i = 0;

    // Vérification initiale : La chaîne ne doit pas être vide
    if (chaine[0] == '\0') {
        return false;
    }

    // 1. Si premier caractère est '-', avancer d'une position
    if (chaine[i] == '-') {
        i++;
    }

    // Cas spécial : si la chaîne ne contient que le signe (ex: "-")
    if (chaine[i] == '\0') {
        return false;
    }

    // 2. Pour chaque caractère jusqu'au '\0'
    while (chaine[i] != '\0') {
        
        // 3. Si caractère n'est pas entre '0' et '9', retourner false 
        if (chaine[i] < '0' || chaine[i] > '9') {
            return false;
        }
        
        i++;
    }

    // 4. Si tous les caractères sont valides, retourner true 
    return true;
}


