#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>    //вертикальний
#include <QHBoxLayout>    //горизонтальний
#include <QMessageBox>
#include <QWidget>
#include <QLabel>


class MainWindow : public QMainWindow
{
    //сигнали та слоти
    Q_OBJECT

public:
    //конструктор
    explicit MainWindow(QWidget *parent = nullptr);
    //деструктор
    ~MainWindow();


private slots:
    void onAddItem();
    void onEditItem();
    void onDeleteItem();
    void onListItemChanged(QListWidgetItem *current);

private:
    //налаштування інтерфейсу
    void buildUi();
    void connectSignals();

    bool isDuplicate(const QString &text) const;

    //елементи інтерфейсу
    QWidget *central;

    QListWidget *listWidget;
    QLineEdit   *lineEdit;
    QPushButton *addBtn;
    QPushButton *editBtn;
    QPushButton *deleteBtn;
};

#endif
