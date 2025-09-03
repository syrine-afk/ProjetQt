#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QPieSeries>
#include <QFileDialog>
#include <QFileInfo>
#include <QVBoxLayout>
#include <QPieSlice>
#include <QChart>
#include <QChartView>
#include <QTextDocument>
#include <QTextStream>
#include <QPrinter>
#include <QDebug>
#include "Qrcode.hpp"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


//lors du l'éxuction

    QIntValidator *intValidator = new QIntValidator(0, 100000000, this); // Only allows integers from 0 to 100000
ui->cin_livreur->setValidator(intValidator);
ui->telephone_livreur->setValidator(intValidator);
ui->salaire_livreur->setValidator(intValidator);
ui->prix_commande->setValidator(intValidator);

QRegularExpression charRegex("[a-zA-Z]*");
QRegularExpressionValidator* charValidator = new QRegularExpressionValidator(charRegex, this);

ui->nom_livreur->setValidator(charValidator);
ui->prenom_livreur->setValidator(charValidator);


ui->tableView_livreur->setModel(l.afficher());
remplir_comboBox_Livreur();
remplir_comboBox_Client();

ui->tableView_commande->setModel(c.afficher());



//calendrier

 QCalendarWidget* calendarWidget = ui->calendarWidget;

 // Clear existing date text formats
 calendarWidget->setDateTextFormat(QDate(), QTextCharFormat());

 QList<QDate> datesList = c.getDatesFromDatabase();

 for (const QDate& targetDate : datesList)
 {
     QTextCharFormat format = calendarWidget->dateTextFormat(targetDate);
     format.setForeground(Qt::blue);
     calendarWidget->setDateTextFormat(targetDate, format);
 }



}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pushButton_2_clicked()
{
ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::on_pushButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);

}

void MainWindow::on_bt_ajouter_livreur_clicked()
{
    //etape1:récupération des données d'apres UI
    QString cin=ui->cin_livreur->text();
    QString nom=ui->nom_livreur->text();
    QString prenom=ui->prenom_livreur->text();
    QString telephone=ui->telephone_livreur->text();
    QString email=ui->email_livreur->text();
    int salaire=ui->salaire_livreur->text().toInt();
    QString sexe=ui->sexe_livreur->currentText();
    QDate naissance=ui->naissance_livreur->date();

    //etape2:Controle de saisie
if(cin==""||nom==""||prenom==""||telephone==""||email==""||salaire==0)
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                QObject::tr( "Tu dois remplir tous les champs"), QMessageBox::Cancel);
    return;
}
if(telephone.length()!=8)
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                QObject::tr( "Le numero doit etre 8 chiffre"), QMessageBox::Cancel);
    return;
}

// Create a QRegularExpression object for email validation
QRegularExpression emailRegex(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");//aa@aa.aa
// Check if the email is valid
if (!emailRegex.match(email).hasMatch()) {
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("L'adresse email est invalide"), QMessageBox::Cancel);
    return;
}

if(cin.length()!=8)
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                QObject::tr( "Le cin doit etre 8 chiffre"), QMessageBox::Cancel);
    return;
}
    //etape3:appel du fonction ajout
livreurs l(cin,nom,prenom,telephone,email,salaire,sexe,naissance);
bool test=l.ajout();
    //etape4:affichage du message , succes ou échoué ! (ajout)
if(test)
{
    QMessageBox::information(nullptr, QObject::tr(""),
                QObject::tr( "Ajout avec succées"), QMessageBox::Cancel);
ui->tableView_livreur->setModel(l.afficher());

ui->cin_livreur->clear();
ui->nom_livreur->clear();
ui->prenom_livreur->clear();
ui->telephone_livreur->clear();
ui->email_livreur->clear();
ui->salaire_livreur->clear();
ui->id_livreur->clear();
ui->naissance_livreur->clear();

remplir_comboBox_Livreur();

int id_livreur=l.chercherId();
addToHistory("Ajout du livreur ", QString::number(id_livreur));

}
else
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                QObject::tr( "Ajout échoué"), QMessageBox::Cancel);
}
}

void MainWindow::on_bt_modifier_livreur_clicked()
{
    //etape1:récupération des données d'apres UI
    QString cin=ui->cin_livreur->text();
    QString nom=ui->nom_livreur->text();
    QString prenom=ui->prenom_livreur->text();
    QString telephone=ui->telephone_livreur->text();
    QString email=ui->email_livreur->text();
    int salaire=ui->salaire_livreur->text().toInt();
    QString sexe=ui->sexe_livreur->currentText();
    QDate naissance=ui->naissance_livreur->date();
    int id_livreur=ui->id_livreur->text().toInt();
    //etape2:Controle de saisie
if(cin==""||nom==""||prenom==""||telephone==""||email==""||salaire==0)
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                QObject::tr( "Tu dois remplir tous les champs"), QMessageBox::Cancel);
    return;
}
if(telephone.length()!=8)
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                QObject::tr( "Le numero doit etre 8 chiffre"), QMessageBox::Cancel);
    return;
}
if(cin.length()!=8)
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                QObject::tr( "Le cin doit etre 8 chiffre"), QMessageBox::Cancel);
    return;
}
// Create a QRegularExpression object for email validation
QRegularExpression emailRegex(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");//aa@aa.aa
// Check if the email is valid
if (!emailRegex.match(email).hasMatch()) {
    QMessageBox::critical(nullptr, QObject::tr(""),
                          QObject::tr("L'adresse email est invalide"), QMessageBox::Cancel);
    return;
}


    //etape3:appel du fonction ajout
livreurs l(id_livreur,cin,nom,prenom,telephone,email,salaire,sexe,naissance);
bool test=l.modifier();
    //etape4:affichage du message , succes ou échoué ! (ajout)
if(test)
{
    QMessageBox::information(nullptr, QObject::tr(""),
                QObject::tr( "Modification avec succées"), QMessageBox::Cancel);
ui->tableView_livreur->setModel(l.afficher());
ui->cin_livreur->clear();
ui->nom_livreur->clear();
ui->prenom_livreur->clear();
ui->telephone_livreur->clear();
ui->email_livreur->clear();
ui->salaire_livreur->clear();
ui->id_livreur->clear();
ui->naissance_livreur->clear();

addToHistory("Modification du livreur ", QString::number(id_livreur));

}
else
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                QObject::tr( "Modification échoué"), QMessageBox::Cancel);
}
}




void MainWindow::on_bt_supprimer_livreur_clicked()
{
    int id_livreur=ui->supprimer_id_livreur->text().toInt();
    if(l.idExists(id_livreur))
    {

        bool test=l.supprimer(id_livreur);
        if(test)
        {
            QMessageBox::information(nullptr, QObject::tr(""),
                        QObject::tr( "Suppresion avec succées "), QMessageBox::Cancel);
            ui->cin_livreur->clear();
            ui->nom_livreur->clear();
            ui->prenom_livreur->clear();
            ui->telephone_livreur->clear();
            ui->email_livreur->clear();
            ui->salaire_livreur->clear();
            ui->id_livreur->clear();
            ui->naissance_livreur->clear();
            ui->supprimer_id_livreur->clear();
            ui->tableView_livreur->setModel(l.afficher());
            remplir_comboBox_Livreur();

            addToHistory("Suppresion du livreur ", QString::number(id_livreur));

        }
        else
        {
            QMessageBox::warning(nullptr, QObject::tr(""),
                        QObject::tr( "Suppression échoué"), QMessageBox::Cancel);
        }
    }
    else
    {
        QMessageBox::warning(nullptr, QObject::tr(""),
                    QObject::tr( "Le id n'existe pas"), QMessageBox::Cancel);
    }

}

void MainWindow::on_tableView_livreur_clicked(const QModelIndex &index)
{
    QAbstractItemModel* model = ui->tableView_livreur->model();

        int row = index.row();
    //etape2:  table du format matrice , recuperation du donne
        QString id_livreur = model->data(model->index(row, 0)).toString();
        QString cin = model->data(model->index(row, 1)).toString();
        QString nom = model->data(model->index(row, 2)).toString();
        QString prenom = model->data(model->index(row, 3)).toString();
        QString telephone = model->data(model->index(row, 4)).toString();
        QString email = model->data(model->index(row, 5)).toString();
        QString salaire = model->data(model->index(row, 6)).toString();
        QString sexe = model->data(model->index(row, 7)).toString();
        QDate naissance = model->data(model->index(row, 8)).toDate();

        //etape3: insertion dans ui  ( lineEdit , comboBox)

        ui->id_livreur->setText(id_livreur);
        ui->cin_livreur->setText(cin);
        ui->nom_livreur->setText(nom);
        ui->prenom_livreur->setText(prenom);
        ui->telephone_livreur->setText(telephone);
        ui->email_livreur->setText(email);
        ui->salaire_livreur->setText(salaire);
        ui->sexe_livreur->setCurrentText(sexe);
        ui->naissance_livreur->setDate(naissance);
}

void MainWindow::remplir_comboBox_Livreur()
{
    ui->id_livreur_commande->clear();

QList<int> liste=l.ListIdLivreur();

for(int i=0 ;i<liste.length();i++)
{
    ui->id_livreur_commande->addItem(QString::number(liste[i]));
}


}

void MainWindow::remplir_comboBox_Client()
{
    ui->id_client_commande->clear();

QList<int> liste=l.ListIdClient();

for(int i=0 ;i<liste.length();i++)
{
    ui->id_client_commande->addItem(QString::number(liste[i]));
}


}

void MainWindow::on_bt_ajouter_commande_clicked()
{
    //etape1:récupération des données d'apres UI

int id_client=ui->id_client_commande->currentText().toInt();
int id_livreur=ui->id_livreur_commande->currentText().toInt();
QString statut=ui->statut_commande->currentText();
QDate date_commande=ui->date_commande->date();
QString nom_produit=ui->nom_commande->text();
QString type_produit=ui->type_commande->text();
int prix=ui->prix_commande->text().toInt();

        //etape2:Controle de saisie
if(nom_produit==""||type_produit==""||prix==0)
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                QObject::tr( "Tu dois remplir tous les champs"), QMessageBox::Cancel);
    return;
}
if(date_commande<QDate::currentDate())

{
    QMessageBox::warning(nullptr, QObject::tr(""),
                QObject::tr( "La date ne doit pas etre au passé"), QMessageBox::Cancel);
    return;
}

//etape3: appel du fonction ajout
Commandes co(id_client,id_livreur,date_commande,statut, nom_produit,type_produit,prix);

bool test =co.ajouter();
//etape4: affichage du message !
if (test)
{
    QMessageBox::information(nullptr, QObject::tr(""),
                QObject::tr( "Ajout avec succées"), QMessageBox::Cancel);
    //refresh du table
    ui->tableView_commande->setModel(co.afficher());
    //clear du formulaire
    ui->id_commande->clear();
    ui->id_client_commande->setCurrentIndex(0);
    ui->id_livreur_commande->setCurrentIndex(0);
    ui->date_commande->setDate(QDate::currentDate());
    ui->nom_commande->clear();
    ui->type_commande->clear();
    ui->prix_commande->clear();
    ui->statut_commande->setCurrentIndex(0);

    //calendrier

     QCalendarWidget* calendarWidget = ui->calendarWidget;

     // Clear existing date text formats
     calendarWidget->setDateTextFormat(QDate(), QTextCharFormat());

     QList<QDate> datesList = c.getDatesFromDatabase();

     for (const QDate& targetDate : datesList)
     {
         QTextCharFormat format = calendarWidget->dateTextFormat(targetDate);
         format.setForeground(Qt::blue);
         calendarWidget->setDateTextFormat(targetDate, format);
     }


}
else
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                QObject::tr( "Ajout avec échoué"), QMessageBox::Cancel);
}
}

void MainWindow::on_bt_modifier_commande_clicked()
{
    //etape1:récupération des données d'apres UI

int id_client=ui->id_client_commande->currentText().toInt();
int id_livreur=ui->id_livreur_commande->currentText().toInt();
QString statut=ui->statut_commande->currentText();
QDate date_commande=ui->date_commande->date();
QString nom_produit=ui->nom_commande->text();
QString type_produit=ui->type_commande->text();
int prix=ui->prix_commande->text().toInt();
int id_commande=ui->id_commande->text().toInt();
        //etape2:Controle de saisie
if(nom_produit==""||type_produit==""||prix==0)
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                QObject::tr( "Tu dois remplir tous les champs"), QMessageBox::Cancel);
    return;
}


//etape3: appel du fonction modifier

bool test =c.modifier(id_commande,id_client,id_livreur,date_commande,statut, nom_produit,type_produit,prix);
//etape4: affichage du message !
if (test)
{
    QMessageBox::information(nullptr, QObject::tr(""),
                QObject::tr( "Modification avec succées"), QMessageBox::Cancel);
    //refresh du table
    ui->tableView_commande->setModel(c.afficher());
    //clear du formulaire
    ui->id_commande->clear();
    ui->id_client_commande->setCurrentIndex(0);
    ui->id_livreur_commande->setCurrentIndex(0);
    ui->date_commande->setDate(QDate::currentDate());
    ui->nom_commande->clear();
    ui->type_commande->clear();
    ui->prix_commande->clear();
    ui->statut_commande->setCurrentIndex(0);


    //calendrier

     QCalendarWidget* calendarWidget = ui->calendarWidget;

     // Clear existing date text formats
     calendarWidget->setDateTextFormat(QDate(), QTextCharFormat());

     QList<QDate> datesList = c.getDatesFromDatabase();

     for (const QDate& targetDate : datesList)
     {
         QTextCharFormat format = calendarWidget->dateTextFormat(targetDate);
         format.setForeground(Qt::blue);
         calendarWidget->setDateTextFormat(targetDate, format);
     }
}
else
{
    QMessageBox::warning(nullptr, QObject::tr(""),
                QObject::tr( "Modification avec échoué"), QMessageBox::Cancel);
}
}

void MainWindow::on_bt_supprimer_commande_clicked()
{
    int id_commande=ui->supprimer_id_commande->text().toInt();
    if(c.idExists(id_commande)==true)
    {

        bool test=c.supprimer(id_commande);
        if(test)
        {
            QMessageBox::information(nullptr, QObject::tr(""),
                        QObject::tr( "Suppresion avec succées "), QMessageBox::Cancel);

            ui->tableView_commande->setModel(c.afficher());
            //clear du formulaire
            ui->id_commande->clear();
            ui->id_client_commande->setCurrentIndex(0);
            ui->id_livreur_commande->setCurrentIndex(0);
            ui->date_commande->setDate(QDate::currentDate());
            ui->nom_commande->clear();
            ui->type_commande->clear();
            ui->prix_commande->clear();
            ui->statut_commande->setCurrentIndex(0);


            //calendrier

             QCalendarWidget* calendarWidget = ui->calendarWidget;

             // Clear existing date text formats
             calendarWidget->setDateTextFormat(QDate(), QTextCharFormat());

             QList<QDate> datesList = c.getDatesFromDatabase();

             for (const QDate& targetDate : datesList)
             {
                 QTextCharFormat format = calendarWidget->dateTextFormat(targetDate);
                 format.setForeground(Qt::blue);
                 calendarWidget->setDateTextFormat(targetDate, format);
             }

        }
        else
        {
            QMessageBox::warning(nullptr, QObject::tr(""),
                        QObject::tr( "Suppression échoué"), QMessageBox::Cancel);
        }
    }
    else
    {
        QMessageBox::warning(nullptr, QObject::tr(""),
                    QObject::tr( "Le id n'existe pas"), QMessageBox::Cancel);
    }

}

void MainWindow::on_tableView_commande_clicked(const QModelIndex &index)
{
    QAbstractItemModel* model = ui->tableView_commande->model();

        int row = index.row();
    //etape2:  table du format matrice , recuperation du donne
        QString id_commande = model->data(model->index(row, 0)).toString();
        QString id_client = model->data(model->index(row, 1)).toString();
        QString id_livreur = model->data(model->index(row, 2)).toString();
        QDate date_commande = model->data(model->index(row, 3)).toDate();
        QString statut = model->data(model->index(row, 4)).toString();
        QString nom = model->data(model->index(row, 5)).toString();
        QString type = model->data(model->index(row, 6)).toString();
        QString prix = model->data(model->index(row, 7)).toString();

        //etape3: insertion dans ui  ( lineEdit , comboBox)

        ui->id_livreur_commande->setCurrentText(id_livreur);
        ui->id_client_commande->setCurrentText(id_client);
        ui->date_commande->setDate(date_commande);
        ui->statut_commande->setCurrentText(statut);
        ui->nom_commande->setText(nom);
        ui->type_commande->setText(type);
        ui->prix_commande->setText(prix);
        ui->id_commande->setText(id_commande);
}

void MainWindow::on_tri_commande_clicked()
{
    QString choix=ui->choix_commande->currentText();
    QString ordre=ui->ordre_commande->currentText();
if(ordre=="ASCENDANT")
{       ui->tableView_commande->setModel(c.tri(choix,"ASC"));

}
else
{
           ui->tableView_commande->setModel(c.tri(choix,"DESC"));

}
}

void MainWindow::on_tri_livreur_clicked()
{
    QString choix=ui->choix_livreur->currentText();
    QString ordre=ui->ordre_livreur->currentText();
if(ordre=="ASCENDANT")
{       ui->tableView_livreur->setModel(l.tri(choix,"ASC"));

}
else
{
           ui->tableView_livreur->setModel(l.tri(choix,"DESC"));

}
}

void MainWindow::on_bt_chercher_livreur_clicked()
{
    QString text=ui->text_chercher_livreur->text();
    QString choix=ui->choix_livreur->currentText();

    ui->tableView_livreur->setModel(l.chercher(choix,text));
}

void MainWindow::on_bt_chercher_commande_clicked()
{
    QString text=ui->text_chercher_commande->text();
    QString choix=ui->choix_commande->currentText();

    ui->tableView_commande->setModel(c.chercher(choix,text));
}

void MainWindow::on_bt_stat_commande_clicked()
{

    QMap<QString, int> stats = c.statistiquesParStatut();

    QPieSeries *series = new QPieSeries();
    //QPieSlice
    for (auto it = stats.begin(); it != stats.end(); ++it) {
        series->append(it.key(), it.value());
    }

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Statistiques des Commandes par statut");

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    QDialog *chartDialog = new QDialog(this);
    chartDialog->setWindowTitle("Graphique des Statistiques");
    chartDialog->setFixedSize(480, 240);
    QVBoxLayout *layout = new QVBoxLayout();
    layout->addWidget(chartView);
    chartDialog->setLayout(layout);

    chartDialog->exec();
}


void MainWindow::on_bt_stat_livreur_clicked()
{

    QMap<QString, int> stats = l.statistiquesParSexe();

    QPieSeries *series = new QPieSeries();
    //QPieSlice
    for (auto it = stats.begin(); it != stats.end(); ++it) {
        series->append(it.key(), it.value());
    }

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Statistiques des Livreurs par sexe");

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    QDialog *chartDialog = new QDialog(this);
    chartDialog->setWindowTitle("Graphique des Statistiques");
    chartDialog->setFixedSize(480, 240);
    QVBoxLayout *layout = new QVBoxLayout();
    layout->addWidget(chartView);
    chartDialog->setLayout(layout);

    chartDialog->exec();
}

void MainWindow::on_bt_pdf_livreur_clicked()
{
    QString strStream;
    QTextStream out(&strStream);

    const int rowCount = ui->tableView_livreur->model()->rowCount();
    const int columnCount = ui->tableView_livreur->model()->columnCount();

    out << "<html>\n"
           "<head>\n"
           "<meta Content=\"Text/html; charset=Windows-1251\">\n"
           "<title>%1</title>\n"
           "<style>\n"
           "table {\n"
           "    width: 100%;\n"
           "    border-collapse: collapse;\n"
           "}\n"
           "th, td {\n"
           "    padding: 8px;\n"
           "    text-align: left;\n"
           "    border-bottom: 1px solid #ddd;\n"
           "}\n"
           "tr:nth-child(even) {\n"
           "    background-color: #f2f2f2;\n"
           "}\n"
           "</style>\n"
           "</head>\n"
           "<body bgcolor=#ffffff link=#5000A0>\n"
           "<center> <H1>Liste des Livreurs</H1></center><br/><br/>\n"
           "<img src=\"path/to/your/image.jpg\" alt=\"Description of image\" style=\"max-width: 100%; height: auto;\">\n"
           "<table>\n";

    // headers
    out << "<thead><tr bgcolor=#f0f0f0> <th>Numero</th>";
    for (int column = 0; column < columnCount; column++)
    {
        if (!ui->tableView_livreur->isColumnHidden(column))
        {
            out << QString("<th>%1</th>").arg(ui->tableView_livreur->model()->headerData(column, Qt::Horizontal).toString());
        }
    }
    out << "</tr></thead>\n";

    // data table
    for (int row = 0; row < rowCount; row++)
    {
        out << "<tr> <td>" << row + 1 << "</td>";
        for (int column = 0; column < columnCount; column++)
        {
            if (!ui->tableView_livreur->isColumnHidden(column))
            {
                QString data = ui->tableView_livreur->model()->data(ui->tableView_livreur->model()->index(row, column)).toString().simplified();
                out << QString("<td>%1</td>").arg((!data.isEmpty()) ? data : QString("&nbsp;"));
            }
        }
        out << "</tr>\n";
    }



    QString fileName = QFileDialog::getSaveFileName((QWidget *)0, "Sauvegarder en PDF", QString(), "*.pdf");
    if (QFileInfo(fileName).suffix().isEmpty())
    {
        fileName.append(".pdf");
    }

    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setPageSize(QPageSize::A4);
    printer.setOutputFileName(fileName);

    QTextDocument doc;
    doc.setHtml(strStream);
    doc.print(&printer);

}

void MainWindow::on_bt_pdf_commande_clicked()
{
    QString strStream;
    QTextStream out(&strStream);

    const int rowCount = ui->tableView_commande->model()->rowCount();
    const int columnCount = ui->tableView_commande->model()->columnCount();

    out << "<html>\n"
           "<head>\n"
           "<meta Content=\"Text/html; charset=Windows-1251\">\n"
           "<title>%1</title>\n"
           "<style>\n"
           "table {\n"
           "    width: 100%;\n"
           "    border-collapse: collapse;\n"
           "}\n"
           "th, td {\n"
           "    padding: 8px;\n"
           "    text-align: left;\n"
           "    border-bottom: 1px solid #ddd;\n"
           "}\n"
           "tr:nth-child(even) {\n"
           "    background-color: #f2f2f2;\n"
           "}\n"
           "</style>\n"
           "</head>\n"
           "<body bgcolor=#ffffff link=#5000A0>\n"
           "<center> <H1>Liste des Livreurs</H1></center><br/><br/>\n"
           "<img src=\"path/to/your/image.jpg\" alt=\"Description of image\" style=\"max-width: 100%; height: auto;\">\n"
           "<table>\n";

    // headers
    out << "<thead><tr bgcolor=#f0f0f0> <th>Numero</th>";
    for (int column = 0; column < columnCount; column++)
    {
        if (!ui->tableView_commande->isColumnHidden(column))
        {
            out << QString("<th>%1</th>").arg(ui->tableView_commande->model()->headerData(column, Qt::Horizontal).toString());
        }
    }
    out << "</tr></thead>\n";

    // data table
    for (int row = 0; row < rowCount; row++)
    {
        out << "<tr> <td>" << row + 1 << "</td>";
        for (int column = 0; column < columnCount; column++)
        {
            if (!ui->tableView_commande->isColumnHidden(column))
            {
                QString data = ui->tableView_commande->model()->data(ui->tableView_commande->model()->index(row, column)).toString().simplified();
                out << QString("<td>%1</td>").arg((!data.isEmpty()) ? data : QString("&nbsp;"));
            }
        }
        out << "</tr>\n";
    }



    QString fileName = QFileDialog::getSaveFileName((QWidget *)0, "Sauvegarder en PDF", QString(), "*.pdf");
    if (QFileInfo(fileName).suffix().isEmpty())
    {
        fileName.append(".pdf");
    }

    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setPageSize(QPageSize::A4);
    printer.setOutputFileName(fileName);

    QTextDocument doc;
    doc.setHtml(strStream);
    doc.print(&printer);

}

void MainWindow::on_bt_historique_clicked()
{
    QString filePath = "/Users/IBRI/Desktop/Projet_Syrine/historique_livreur.txt";
    QFile file(filePath);

    // Vérifier si le fichier peut être ouvert en mode lecture
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Erreur", "Impossible d'ouvrir le fichier d'historique.");
        return;
    }

    // Lire tout le contenu du fichier historique
    QTextStream in(&file);
    QString historyContent = in.readAll();

    // Afficher le contenu dans une boîte de dialogue ou une zone de texte
    QMessageBox::information(this, "Historique des actions", historyContent);

    // Fermer le fichier
    file.close();
}

void MainWindow::addToHistory(const QString &action, const QString &id)
{
    // Chemin du fichier historique
    QString filePath = "/Users/IBRI/Desktop/Projet_Syrine/historique_livreur.txt";
    QFile file(filePath);

    // Ouvrir le fichier en mode ecrire
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        qDebug() << "Erreur lors de l'ouverture du fichier historique.";
        return;
    }

    // Créer un flux texte pour écrire dans le fichier
    QTextStream out(&file);

    // Obtenir la date et l'heure actuelles
    QDateTime currentDateTime = QDateTime::currentDateTime();

    // Écrire l'action dans le fichier historique avec la date et l'heure
    out << currentDateTime.toString("yyyy-MM-dd hh:mm:ss") << " - " << action;
    if (!id.isEmpty()) {
        out << ": " << id;
    }
    out << "\n";

    // Fermer le fichier
    file.close();
}

void MainWindow::on_bt_qr_code_commande_clicked()
{
    //Creation du text pour inserer dans le qrCode aprés !!!
    int id_commande=ui->id_commande->text().toInt();
   QString text=l.TextQrCode(id_commande) ;

    //creation du qrCode !! et inserer le text dans le qr !!
    using namespace qrcodegen;
   QrCode qr = QrCode::encodeText(text.toUtf8().data(), QrCode::Ecc::MEDIUM);

   //creation du noir et blanc    ddesign du qr !
                    qint32 sz = qr.getSize();
                    QImage im(sz, sz, QImage::Format_RGB32);
                    QRgb black = qRgb(0, 0, 0);
                    QRgb white = qRgb(255, 255, 255);

                    for (int y = 0; y < sz; y++) {
                        for (int x = 0; x < sz; x++) {
                            im.setPixel(x, y, qr.getModule(x, y) ? black : white);
                        }
                    }

                    //insertion du qr Code dans label !! pour l'affichage !
                    ui->qrcode->setPixmap(QPixmap::fromImage(im.scaled(200, 200, Qt::KeepAspectRatio, Qt::FastTransformation), Qt::MonoOnly));


}

void MainWindow::on_bt_go_to_calendrier_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
}
void MainWindow::on_bt_go_back_to_commande_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);

}


void MainWindow::on_calendarWidget_clicked(const QDate &date)
{
ui->tableView_calendrier->setModel(c.afficherByDate(date));
}

