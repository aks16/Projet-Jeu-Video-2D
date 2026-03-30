#include <vector>

#include "Moteur.h"
#include "Image.h"
#include "Personnage.h"

using namespace std;

int main(int, char**) // Version special du main, ne pas modifier
{
    // Initialisation du jeu
    Moteur moteur("Mon super jeu vidéo");

    // TODO: charger images, creer personnages, etc.

    bool quitter = false;

    Image fond;
    try{
        fond = Image(moteur,"assets/fond.png");
    }catch(invalid_argument &e){
        cerr<<"ERR : image introuvable"<<endl;
    }

    Image coffreF(moteur,"assets/coffre_ferme.png");
    Image coffreO(moteur,"assets/coffre_ouvert.png");
    bool coffreOuvert=false;
    int coffreX=0;
    int coffreY=0;
// Création du personnage à la position (0, 0)
    Image TilesheetPerso(moteur,"assets/personnages.png");
    Personnage heros(TilesheetPerso,0,0, 4,0, BAS);

    Personnage ennemi1(TilesheetPerso,5*TAILLE_CASE,TAILLE_CASE, 1,4 ,HAUT);
    Personnage ennemi2(TilesheetPerso,TAILLE_CASE,5*TAILLE_CASE, 10,0, DROIT);


    // Boucle de jeu, appelee a chaque fois que l'ecran doit etre mis a jour
    // (en general, 60 fois par seconde)
    while (!quitter)
    {
    // I. Gestion des evenements
    Evenement evenement = moteur.evenementRecu();
    while (evenement != AUCUN)
    {
        switch (evenement)
        {
        // ESPACE_APPUYE = ouvre le coffre
        case ESPACE_APPUYE:
            //coffreOuvert=true;
            heros.changerSkin();
            break;


        // DROITE_APPUYE = deplace d'une case vers la droite
        case DROITE_APPUYE:
            //coffreX+=16;
            heros.allerDroite();
            break;
        // GAUCHE_APPUYE = deplace d'une case vers la gauche
        case GAUCHE_APPUYE:
            //coffreX-=16;
            heros.allerGauche();
            break;
        // BAS_APPUYE = deplace d'une case vers le bas
        case BAS_APPUYE:
            //coffreY+=16;
            heros.allerBas();
            break;
        // HAUT_APPUYE = deplace d'une case vers le haut
        case HAUT_APPUYE:
            //coffreY-=16;
            heros.allerHaut();
            break;



        // QUITTER = croix de la fenetre ou Echap
        case QUITTER_APPUYE:
          quitter = true;
            break;
        // TODO: gerer les autres evenements
        default:
            break;
      }

        evenement = moteur.evenementRecu();
    }

    // II. Mise à jour de l'état du jeu
    if(moteur.animationsAmettreAjour()){
        ennemi1.avancer();
        ennemi2.avancer();
    }

    // TODO: faire bouger vos personnages, etc.

    // III. Generation de l'image à afficher

    moteur.initialiserRendu(); // efface ce qui avait ete affiche precedemment et reinitalise en ecran noir


    // TODO: afficher vos personnages, objets, etc.
    fond.dessiner(0,0);

    /* dessin coffre ouvert/fermé
    if(!coffreOuvert){
        coffreF.dessiner(coffreX,coffreY);
    }else{
        coffreO.dessiner(coffreX,coffreY);
    }
    */

    heros.dessiner();
    ennemi1.dessiner();
    ennemi2.dessiner();

    /*
      Affiche l'image en se cadencant sur la frequence de
      rafraichissement de l'ecran (donc va en general mettre le
      programme en pause jusqu'a ce que l'ecran soit rafraichi). En
      general, 60 images fois par seconde, mais ca peut dependre du
      materiel
    */
    moteur.finaliserRendu();
    }

    return 0;
}
