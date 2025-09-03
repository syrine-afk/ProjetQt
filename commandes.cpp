#include "commandes.h"
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QDate>

Commandes::Commandes()
{
    id_commande = 0;
    id_client = 0;
    id_livreur = 0;
    date_commande = QDate::currentDate();
    statut = "";
    nom_produit = "";
    type_produit = "";
    prix_totale = 0;
}

Commandes::Commandes(int id_commande, int id_client, int id_livreur, QDate date_commande, QString statut, QString nom_produit,QString type_produit, int prix_totale)
{
    this->id_commande = id_commande;
    this->id_client = id_client;
    this->id_livreur = id_livreur;
    this->date_commande = date_commande;
    this->statut = statut;
    this->nom_produit = nom_produit;
    this->type_produit = type_produit;
    this->prix_totale = prix_totale;
}
Commandes::Commandes( int id_client, int id_livreur, QDate date_commande, QString statut, QString nom_produit,QString type_produit, int prix_totale)
{
    this->id_client = id_client;
    this->id_livreur = id_livreur;
    this->date_commande = date_commande;
    this->statut = statut;
    this->nom_produit = nom_produit;
    this->prix_totale = prix_totale;
    this->type_produit = type_produit;

}
bool Commandes::ajouter()
{
    QSqlQuery query;

    query.prepare("INSERT INTO COMMANDES ( ID_Client, ID_Livreur, Date_Commande, Statut, Nom_Produit, Type_Produit, Prix_Totale) "
                  "VALUES ( :ID_Client, :ID_Livreur, :Date_Commande, :Statut, :Nom_Produit, :Type_Produit, :Prix_Totale)");

    query.bindValue(":ID_Client", id_client);
    query.bindValue(":ID_Livreur", id_livreur);
    query.bindValue(":Date_Commande", date_commande);
    query.bindValue(":Statut", statut);
    query.bindValue(":Nom_Produit", nom_produit);
    query.bindValue(":Type_Produit", type_produit);
    query.bindValue(":Prix_Totale", prix_totale);

    return query.exec();
}

QSqlQueryModel* Commandes::afficher()
{
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM COMMANDES");
    return model;
}

bool Commandes::supprimer(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM COMMANDES WHERE ID_Commande = :id");
    query.bindValue(":id", id);
    return query.exec();
}

bool Commandes::idExists(int id)
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM COMMANDES WHERE ID_Commande = :id");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        return count > 0;
    }

    return false;
}

bool Commandes::modifier(int id_commande, int id_client, int id_livreur, QDate date_commande, QString statut, QString nom_produit,QString type_produit, int prix_totale)
{
    QSqlQuery query;

    query.prepare("UPDATE COMMANDES SET ID_Client = :ID_Client, ID_Livreur = :ID_Livreur, Date_Commande = :Date_Commande, Statut = :Statut, Nom_Produit = :Nom_Produit, Type_Produit = :Type_Produit, Prix_Totale = :Prix_Totale WHERE ID_Commande = :ID_Commande");
    query.bindValue(":ID_Commande", id_commande);
    query.bindValue(":ID_Client", id_client);
    query.bindValue(":ID_Livreur", id_livreur);
    query.bindValue(":Date_Commande", date_commande);
    query.bindValue(":Statut", statut);
    query.bindValue(":Nom_Produit", nom_produit);
    query.bindValue(":Type_Produit", type_produit);
    query.bindValue(":Prix_Totale", prix_totale);

    return query.exec();
}

QSqlQueryModel* Commandes::chercher(QString column, QString text)
{
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM COMMANDES WHERE " + column + " LIKE '%" + text + "%'");
    return model;
}

QSqlQueryModel* Commandes::tri(QString column, QString choix)
{
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM COMMANDES ORDER BY " + column + " " + choix);//ASC DESC
    return model;
}

int Commandes::countStatut(const QString& statut)
{
    int count = 0;

    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM COMMANDES WHERE Statut = :Statut");
    query.bindValue(":Statut", statut);

    if (query.exec() && query.next()) {
        count = query.value(0).toInt();
    }

    return count;
}


QMap<QString, int> Commandes::statistiquesParStatut() {
    QMap<QString, int> StatutStats;

    QSqlQuery query;
    query.prepare("SELECT STATUT, COUNT(*) as count FROM COMMANDES GROUP BY STATUT");
//SELECT juste column statut ! apres groupe par statut  jm3at en attente ta7t b3dhhom o
//b3d par example en cours ! o b3d ye7sebb i5alyy wa7da bark men kol groupe o bjanbha 9dh m3awda men mara !

//en attente
//en attente
//en cours

//apres count !!

//en attente 2
//en cours 1
//annulé 0

    if (query.exec()) {
        while (query.next()) {
            QString statut = query.value(0).toString();
            int count = query.value(1).toInt();
            StatutStats[statut] = count;
        }
    } else {
    }

    return StatutStats;
}


QList<QDate> Commandes::getDatesFromDatabase() {
    QList<QDate> datesList;

    QSqlQuery query;
    query.prepare("SELECT DATE_COMMANDE FROM COMMANDES ");

    if (query.exec()) {
        while (query.next()) {
            QDate date = query.value(0).toDate();
            if (date.isValid()) {
                datesList.append(date);
            }
        }
    }

    return datesList;
}

QSqlQueryModel * Commandes::afficherByDate(QDate date)
{
    QSqlQueryModel *model = new QSqlQueryModel();
    QSqlQuery query;

    query.prepare("SELECT * FROM COMMANDES WHERE DATE_COMMANDE = :date");
    query.bindValue(":date", date);

    if (!query.exec()) {
        return nullptr;
    }

    model->setQuery(query);
    return model;
}
