#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "livreurs.h"
#include "commandes.h"
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_2_clicked();

    void on_pushButton_clicked();

    void on_bt_ajouter_livreur_clicked();

    void on_bt_modifier_livreur_clicked();

    void on_bt_supprimer_livreur_clicked();

    void on_tableView_livreur_clicked(const QModelIndex &index);
    void remplir_comboBox_Client();
    void remplir_comboBox_Livreur();

    void on_bt_ajouter_commande_clicked();

    void on_bt_modifier_commande_clicked();

    void on_bt_supprimer_commande_clicked();

    void on_tableView_commande_clicked(const QModelIndex &index);

    void on_tri_commande_clicked();

    void on_tri_livreur_clicked();

    void on_bt_chercher_livreur_clicked();

    void on_bt_chercher_commande_clicked();

    void on_bt_stat_commande_clicked();

    void on_bt_stat_livreur_clicked();

    void on_bt_pdf_livreur_clicked();

    void on_bt_pdf_commande_clicked();

    void on_bt_historique_clicked();

    void addToHistory(const QString &action, const QString &serviceName);

    void on_bt_qr_code_commande_clicked();

    void on_bt_go_to_calendrier_clicked();

    void on_calendarWidget_clicked(const QDate &date);

    void on_bt_go_back_to_commande_clicked();

private:
    Ui::MainWindow *ui;

    livreurs l;
    Commandes c;

};
#endif // MAINWINDOW_H
