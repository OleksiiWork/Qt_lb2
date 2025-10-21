#include "mainwindow.h"

// Конструктор класу
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    //інтерфейс
    buildUi();
    //підключення сигналів та слотів
    connectSignals();
}

//деструктор
MainWindow::~MainWindow() {}

void MainWindow::buildUi()
{
    //центральний віджет
    central = new QWidget(this);
    setCentralWidget(central);

    //інтерфейс

    lineEdit = new QLineEdit(this);
    lineEdit->setPlaceholderText("Введіть текст запису...");

    addBtn = new QPushButton("Додати", this);
    editBtn = new QPushButton("Редагувати", this);
    deleteBtn = new QPushButton("Видалити", this);

    listWidget = new QListWidget(this);

    //лейаути
    //по горизонталі
    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(addBtn);
    buttonLayout->addWidget(editBtn);
    buttonLayout->addWidget(deleteBtn);

    //по вертикалі
    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(new QLabel("Текстовий запис:", this));
    mainLayout->addWidget(lineEdit);
    mainLayout->addLayout(buttonLayout); //вбудування кнопок
    mainLayout->addWidget(listWidget);

    //головний макет
    central->setLayout(mainLayout);
}
    //з'єднання сигналів з кнопками
void MainWindow::connectSignals()
{
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddItem);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::onEditItem);
    connect(deleteBtn, &QPushButton::clicked, this, &MainWindow::onDeleteItem);
    connect(listWidget, &QListWidget::currentItemChanged,
            this, &MainWindow::onListItemChanged);
}

    //дублікати
bool MainWindow::isDuplicate(const QString &text) const
{
    return !listWidget->findItems(text, Qt::MatchExactly).isEmpty();
}

    //новий елемент
void MainWindow::onAddItem()
{
    const QString text = lineEdit->text().trimmed();

    if (text.isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Поле вводу не може бути порожнім.");
        return;
    }

    if (isDuplicate(text)) {
        QMessageBox::warning(this, "Помилка", "Такий запис вже існує у списку.");
        return;
    }

    listWidget->addItem(text);

    lineEdit->clear();
}

    //редакт
void MainWindow::onEditItem()
{
    QListWidgetItem *currentItem = listWidget->currentItem();

    if (!currentItem) {
        QMessageBox::warning(this, "Помилка", "Спочатку оберіть елемент для редагування.");
        return;
    }

    const QString newText = lineEdit->text().trimmed();

    if (newText.isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Поле вводу не може бути порожнім.");
        return;
    }

    if (newText != currentItem->text() && isDuplicate(newText)) {
        QMessageBox::warning(this, "Помилка", "Такий запис вже існує у списку.");
        return;
    }

    currentItem->setText(newText);
    lineEdit->clear();
}



    //видалення
void MainWindow::onDeleteItem()
{

    QListWidgetItem *currentItem = listWidget->currentItem();

    if (!currentItem) {
        QMessageBox::warning(this, "Помилка", "Спочатку оберіть елемент для видалення.");
        return;
    }

    delete listWidget->takeItem(listWidget->row(currentItem));

    lineEdit->clear();
}

//вибрати елемент щоб змінити
void MainWindow::onListItemChanged(QListWidgetItem *current)
{
    if (current) {
        //якщо обрано існуючий елемент, копіюємо у запис
        lineEdit->setText(current->text());
    } else {
        lineEdit->clear();
    }
}
