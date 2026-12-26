// Liaison avec un serveur RzParty : TCP, TLS, WebSocket et Socket.IO, dans un fil d'exécution à part.
#pragma once
typedef enum { L_FERME, L_CONNEXION, L_PRET, L_ERREUR } EtatLien;
void lieInit(void); void lieFin(void);
void lieOuvre(const char *adresse);        // « rzparty.fr », « https://… » ou « http://192.168.1.50:5555 »
void lieFerme(void);
EtatLien lieEtat(void); const char *lieErreur(void);
void lieEnvoie(const char *paquet);        // paquet Socket.IO (« 42[…] »)
void lieTermine(void);                    // attend (peu) que tout soit parti
char *lieRecoit(void);                     // prochain paquet reçu, à libérer ; NULL s'il n'y en a pas
