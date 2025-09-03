#include "livreurs.h"
//constructeur
#include <QSqlQuery>
#include <QSqlQueryModel>
livreurs::livreurs()
{
id_livreur=0;
cin="";
prenom="";
telephone="";
nom="";
email="";
salaire=0;
sexe="";
date_naissance=QDate::currentDate();
}

livreurs::livreurs(int id_livreur,QString cin,QString nom ,QString prenom,QString telephone,QString email,int salaire,QString sexe,QDate date_naissance)
{
    this->id_livreur=id_livreur;
    this->cin=cin;
    this->prenom=prenom;
    this->telephone=telephone;
    this->nom=nom;
    this->email=email;
    this->salaire=salaire;
    this->sexe=sexe;
    this->date_naissance=date_naissance;
}

livreurs::livreurs(QString cin,QString nom ,QString prenom,QString telephone,QString email,int salaire,QString sexe,QDate date_naissance)
{
    this->cin=cin;
    this->prenom=prenom;
    this->telephone=telephone;
    this->nom=nom;
    this->email=email;
    this->salaire=salaire;
    this->sexe=sexe;
    this->date_naissance=date_naissance;
}

//fonction
bool livreurs::ajout()
{
QSqlQuery query;
query.prepare("INSERT INTO LIVREURS (CIN,NOM,PRENOM,TELEPHONE,EMAIL,SALAIRE,SEXE,DATE_DE_NAISSANCE)"
              "VALUES(:CIN,:NOM,:PRENOM,:TELEPHONE,:EMAIL,:SALAIRE,:SEXE,:DATE_DE_NAISSANCE)");

query.bindValue(":CIN",cin);
query.bindValue(":NOM",nom);
query.bindValue(":PRENOM",prenom);
query.bindValue(":TELEPHONE",telephone);
query.bindValue(":EMAIL",email);
query.bindValue(":SALAIRE",salaire);
query.bindValue(":SEXE",sexe);
query.bindValue(":DATE_DE_NAISSANCE",date_naissance);


if(query.exec()==true)
{
    return true;
}
else
{
    return false;
}
}

bool livreurs::modifier()
{
    QSqlQuery query;
query.prepare("UPDATE LIVREURS SET CIN=:CIN,NOM=:NOM,PRENOM=:PRENOM,TELEPHONE=:TELEPHONE,EMAIL=:EMAIL,SALAIRE=:SALAIRE,SEXE=:SEXE,DATE_DE_NAISSANCE=:DATE_DE_NAISSANCE   WHERE ID_LIVREUR=:id_livreur");

query.bindValue(":id_livreur",id_livreur);
query.bindValue(":CIN",cin);
query.bindValue(":NOM",nom);
query.bindValue(":PRENOM",prenom);
query.bindValue(":TELEPHONE",telephone);
query.bindValue(":EMAIL",email);
query.bindValue(":SALAIRE",salaire);
query.bindValue(":SEXE",sexe);
query.bindValue(":DATE_DE_NAISSANCE",date_naissance);

return query.exec();//true==true =>true , false==true =>false
}

bool livreurs::supprimer(int id)
{
    QSqlQuery query;
query.prepare("DELETE FROM LIVREURS WHERE ID_LIVREUR=:id");
query.bindValue(":id",id);
return query.exec();
}

QSqlQueryModel* livreurs::afficher()
{
QSqlQueryModel* model=new QSqlQueryModel();
model->setQuery("SELECT * FROM LIVREURS");
return model;
}

QSqlQueryModel* livreurs::chercher(QString column, QString text)
{
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM LIVREURS WHERE " + column + " LIKE '%" + text + "%'");
    return model;
}

QSqlQueryModel* livreurs::tri(QString column, QString choix)
{
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM LIVREURS ORDER BY " + column + " " + choix);
    return model;
}
bool livreurs::idExists(int id)
{
QSqlQuery query;
query.prepare("SELECT COUNT(*) FROM LIVREURS WHERE ID_LIVREUR = :id");
query.bindValue(":id", id);

if (query.exec() && query.next()) {
    int count = query.value(0).toInt();
    return count > 0;
}

return false;
}
QList<int> livreurs::ListIdLivreur(){
QList<int> Liste;

QSqlQuery query;
query.prepare("SELECT ID_LIVREUR FROM LIVREURS ");
if(query.exec())
{
    while(query.next())
    {
        Liste.append(query.value(0).toInt());
    }
}
return Liste;

}

QList<int> livreurs::ListIdClient(){
QList<int> Liste;

QSqlQuery query;
query.prepare("SELECT ID_CLIENT FROM CLIENTS ");
if(query.exec())
{
    while(query.next())
    {
        Liste.append(query.value(0).toInt());
    }
}
return Liste;

}


QMap<QString, int> livreurs::statistiquesParSexe() {
    QMap<QString, int> SexeStats;

    QSqlQuery query;
    query.prepare("SELECT SEXE, COUNT(*) as count FROM LIVREURS GROUP BY SEXE");

    if (query.exec()) {
        while (query.next()) {
            QString sexe = query.value(0).toString();
            int count = query.value(1).toInt();
            SexeStats[sexe] = count;
        }
    } else {
    }

    return SexeStats;
}
int livreurs::chercherId()
{
    int id_livreur=0;
    QSqlQuery query;
query.prepare("SELECT ID_LIVREUR FROM LIVREURS WHERE CIN=:CIN AND NOM=:NOM AND PRENOM=:PRENOM AND TELEPHONE=:TELEPHONE AND EMAIL=:EMAIL AND SALAIRE=:SALAIRE AND SEXE=:SEXE AND DATE_DE_NAISSANCE=:DATE_DE_NAISSANCE ");
query.bindValue(":CIN",cin);
query.bindValue(":NOM",nom);
query.bindValue(":PRENOM",prenom);
query.bindValue(":TELEPHONE",telephone);
query.bindValue(":EMAIL",email);
query.bindValue(":SALAIRE",salaire);
query.bindValue(":SEXE",sexe);
query.bindValue(":DATE_DE_NAISSANCE",date_naissance);

if(query.exec() && query.next())
{

        id_livreur=query.value("ID_LIVREUR").toInt();

}
return id_livreur;
}

QString livreurs::TextQrCode(int id_commande)
{
    QString text = "";
    QSqlQuery query;

    // Prepare the query with a WHERE clause for filtering by id_commande
    query.prepare("SELECT co.id_commande, co.id_client, co.id_livreur, co.date_commande, co.statut, "
                  "co.nom_produit, co.type_produit, co.prix_totale, "
                  "c.nom, c.prenom, c.telephone, c.gouvernorat, c.delegation, c.adresse, "
                  "l.nom, l.prenom FROM COMMANDES co "
                  "JOIN CLIENTS c ON co.id_client = c.id_client "
                  "JOIN LIVREURS l ON co.id_livreur = l.id_livreur "
                  "WHERE co.id_commande = :id_commande");
    query.bindValue(":id_commande", id_commande);

    if (query.exec() && query.next())
    {
        QString id_client = query.value(1).toString();
        QString id_livreur = query.value(2).toString();
        QString date_commande = query.value(3).toString();
        QString statut = query.value(4).toString();
        QString nom_produit = query.value(5).toString();
        QString type_produit = query.value(6).toString();
        QString prix_totale = query.value(7).toString();
        QString nom_client = query.value(8).toString();
        QString prenom_client = query.value(9).toString();
        QString telephone = query.value(10).toString();
        QString gouvernorat = query.value(11).toString();
        QString delegation = query.value(12).toString();
        QString adresse = query.value(13).toString();
        QString nom_livreur = query.value(14).toString();
        QString prenom_livreur = query.value(15).toString();

        text = "ID_commande = " + query.value(0).toString() +
               "\n ID_client = " + id_client +
               "\n ID_livreur = " + id_livreur +
               "\n Date_commande = " + date_commande +
               "\n Statut = " + statut +
               "\n Nom_produit = " + nom_produit +
               "\n Type_produit = " + type_produit +
               "\n Prix_totale = " + prix_totale +
               "\n Nom_client = " + nom_client +
               "\n Prenom_client = " + prenom_client +
               "\n Telephone = " + telephone +
               "\n Gouvernorat = " + gouvernorat +
               "\n Delegation = " + delegation +
               "\n Adresse = " + adresse +
               "\n Nom_livreur = " + nom_livreur +
               "\n Prenom_livreur = " + prenom_livreur;
    }
    else
    {
        // Handle the case where no results are found
        text = "No results found for ID_commande: " + QString::number(id_commande);
    }

    return text;
}
