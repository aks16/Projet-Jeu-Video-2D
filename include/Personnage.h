#ifndef PERSONNAGE
#define PERSONNAGE

#include "Image.h"
#include <string>
#include <vector>
using namespace std;

enum direction {
      BAS,      //0
      GAUCHE,   //1
      DROIT,    //2
      HAUT      //3
};



class Personnage{
private:
    Image _perso;
    int _coordX;
    int _coordY;
    int _skin_x;
    int _skin_y;
    int _dir;
public:
    Personnage();
    Personnage(Image&,int, int, int, int, direction);

    int getCoordX(){return _coordX;}
    int getCoordY(){return _coordY;}

    void dessiner();
    void allerDroite();
    void allerGauche();
    void allerBas();
    void allerHaut();

    void changerSkin();

    void avancer();

    bool touche(Personnage&);
};





#endif // PERSONNAGE
