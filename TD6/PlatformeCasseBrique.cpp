#include "PlatformeCasseBrique.h"
#include <string>
#include <iostream>
#include <random>


PlateformeCasseBrique::PlateformeCasseBrique(SDL_Renderer *renderer): monRenderer(renderer){
    initJoueurBalle();

    for (int ligne = 0; ligne < 5; ligne++) {
        for (int colonne = 0; colonne < 10; colonne++) {

            Brique briques;

            briques.y = 100 + ligne * (ReglageJeu::LONGUEUR_BRIQUE + ReglageJeu::ESPACE_BRIQUE);
            briques.x = 120 + colonne * (ReglageJeu::LONGUEUR_BRIQUE + ReglageJeu::ESPACE_BRIQUE);

            //monVectBriques.push_back(briques); ////mise en commentaire pour mettre en place les briques bonus
            if (ligne == 2 && colonne == 4) { 
                briques.solide = 2;
            }
            monVectBriques.push_back(briques); //on le déplace ici

            if (ligne == 1 && colonne == 5) {
                briques.type = 1;
            }
        }
    }


    monRenderer = renderer;
    
}


void
PlateformeCasseBrique::initJoueurBalle(){
    monPlateau.x = ReglageJeu::LARGEUR_FENETRE/2.0;
    monPlateau.y = ReglageJeu::HAUTEUR_FENETRE - ReglageJeu::HAUTEUR_FENETRE/8.0 ;
    monPlateau.vitesse = 0; //je rajoute cette ligne car sinon le plateau PART à droite hors screen
    
    Balle b;
    b.x = monPlateau.x + monPlateau.largeur / 2;
    b.y = monPlateau.y - ReglageJeu::LARGEUR_BALLE;
    b.vDirX = 3.0;
    b.vDirY = -3.0;
    monVectBalles.push_back(b);
    

    //generations des elements aleatoires nécessaires
   

    ////boucle qui crée 10 balles aléatoires
    //for (int i = 0; i < 10; i++) {
    //    Balle balleRdm;

    //    //position aléatoire
    //    balleRdm.x = rand() % ReglageJeu::LARGEUR_FENETRE;
    //    balleRdm.y = rand() % (ReglageJeu::HAUTEUR_FENETRE/2);

    //    //vitesse aléatoire entre 6 et -6 (parce que de base la vitesse est à 5 -5
    //    balleRdm.vDirX = rand() % 6 - 6;
    //    if (balleRdm.vDirX == 0)
    //        balleRdm.vDirX = 1;

    //    balleRdm.vDirY = rand() % 6 - 6;
    //    if (balleRdm.vDirY == 0)
    //        balleRdm.vDirY = -1;

    //    // couleurs aleatoires sur les canaux RGB (et l'alpha)
    //    balleRdm.c = {
    //        (Uint8)(rand() % 256), //R
    //        (Uint8)(rand() % 256), //G
    //        (Uint8)(rand() % 256), //B
    //        255 //Alpha
    //    };

    //    monVectBalles.push_back(balleRdm);
    //}
}

void PlateformeCasseBrique::miseAjourPosPlateau(){
    
    monPlateau.x += monPlateau.vitesse;

}



void
PlateformeCasseBrique::miseAjourVectVitesse(Balle &uneBalle){
    if (uneBalle.x >=  ReglageJeu::LARGEUR_FENETRE-1 || uneBalle.x <  0){
        uneBalle.vDirX *= -1;
    }
    //on ne veut plus qu'elle rebondisse en bas de l'écran donc on commente 
    /*if (uneBalle.y >=  ReglageJeu::HAUTEUR_FENETRE-1 || uneBalle.y <  0){
        uneBalle.vDirY *= -1;
    }*/
    if (uneBalle.y < 0) {
        uneBalle.vDirY *= -1;
    }

    if (monPlateau.collision(uneBalle)) {
        uneBalle.vDirY *= -1;
    }
    for (Brique& b : monVectBriques) {
        if (b.solide && b.collision(uneBalle)) {
            uneBalle.vDirY *= -1;
           


            //brique agrandissement
            if (b.type = 1) {
                if (!plateauAgrandit) {
                    monPlateau.x -= 30;
                    monPlateau.largeur = 150;
                    plateauAgrandit = true;
                }

               tempsFinAgrandissement = SDL_GetTicks() + 6000;
            }

            //brique multiballe
            if (b.solide == 2) {
                Balle newBalle = uneBalle;
                newBalle.vDirX *= -1;
                monVectBalles.push_back(newBalle);
            }
            b.solide--;
            break;
        }
    }

}

bool
PlateformeCasseBrique::tick(){
    SDL_SetRenderDrawColor(monRenderer, ReglageJeu::COL_BG.r,
                           ReglageJeu::COL_BG.g,
                           ReglageJeu::COL_BG.b,
                           255);
    SDL_RenderClear(monRenderer);
    SDL_Event event;
    // Gestion du clavier
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            // Réponse à la question 1.3 ici:
            abandon = true;
        }

        if( event.type == SDL_KEYDOWN && event.key.repeat == 0 )
        {
            switch( event.key.keysym.sym )
            {
                case SDLK_LEFT:
                    monPlateau.vitesse = -15.0;
                    break;
                case SDLK_RIGHT:
                    monPlateau.vitesse  = 15.0;
                    break;
            }
        }
        //If a key was released
        else if( event.type == SDL_KEYUP && event.key.repeat == 0 )
        {
            //Adjust the velocity
            switch( event.key.keysym.sym )
            {
                case SDLK_LEFT:
                    monPlateau.vitesse = 0.0;
                    break;
                case SDLK_RIGHT:
                    monPlateau.vitesse = 0.0;
                    break;
            }
        }
    }
    miseAjourPosPlateau();

    for (Brique& briques : monVectBriques) {
        briques.render(monRenderer);
    }
    // Mise à jour balle:
    // Suppression des doublons
    monVectBalles.remove_if(Balle::ballePerdue);
    for(auto &b: monVectBalles){
        b.render(monRenderer);
        b.x = ((int) (b.x+b.vDirX));
        b.y = ((int) (b.y+b.vDirY));
        miseAjourVectVitesse(b);

        //estPerdue devients TRUE pour la condition de lose
        b.x = ((int)(b.x + b.vDirX));
        b.y = ((int)(b.y + b.vDirY));

        if (b.y > monPlateau.y + monPlateau.epaisseur) {
            b.estPerdue = true;
        }

        miseAjourVectVitesse(b);
    }

    // Vérification du temps d'agrandissement
    if (plateauAgrandit && SDL_GetTicks() >= tempsFinAgrandissement) {
        monPlateau.largeur = ReglageJeu::LARGEUR_PLATEAU;
        monPlateau.x += 30;
        plateauAgrandit = false;
    }

    // Affichage Joueur
    monPlateau.render(monRenderer);
    
    //affichage des 3 plateaux de vie
    SDL_SetRenderDrawColor(monRenderer, 240, 100, 80, 255);

    for (int i = 0; i < vies; i++) {
        SDL_Rect vie = { 20 + i * 30, 615, 20, 6 };
        SDL_RenderFillRect(monRenderer, &vie);
    }

    if (monVectBalles.size()==0 && vies > 0){
        vies--;

        if (vies > 0) {
            initJoueurBalle();}
    }
    SDL_RenderPresent(monRenderer);
    return  true;
}



bool PlateformeCasseBrique::gameOver(){
    //return monVectBalles.size() <= 0 || abandon;
    return vies <= 0 || abandon;
}



void fillCircle(SDL_Renderer *renderer, int x, int y, int radius, SDL_Color color)
{
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
    for (int w = 0; w < radius * 2; w++)
    {
        for (int h = 0; h < radius * 2; h++)
        {
            int dx = radius - w;
            int dy = radius - h;
            if ((dx*dx + dy*dy) <= (radius * radius))
            {
                SDL_RenderDrawPoint(renderer, x + dx, y + dy);
            }
        }
    }
}


