#include "mainwindow.hpp"
#include "calc_widget.hpp"
#include <QLineEdit>
#include <QListWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>

MainWindow::MainWindow():
    m_historyWidget(new QListWidget(this)),
    m_currentExpression(new QLineEdit(this)),
    m_calcWidget(new CalcWidget())
{
    const QSize calcSize = m_calcWidget->size();

    m_currentExpression->setFixedSize(calcSize.width(), 40);
    m_currentExpression->setReadOnly(true);

    int historyHeight = calcSize.height() + m_currentExpression->height();
    m_historyWidget->setFixedSize(calcSize.width(), historyHeight);

    QHBoxLayout* mainHLay = new QHBoxLayout(this);
    QVBoxLayout* rightVLay = new QVBoxLayout();

    this->setLayout(mainHLay);

    connect(m_calcWidget, &CalcWidget::equalsClicked, this, &MainWindow::onButtonClicked);
    connect(m_calcWidget, &CalcWidget::equalClicked, this, &MainWindow::onEqualClicked);

    rightVLay->addWidget(m_currentExpression);
    rightVLay->addWidget(m_calcWidget);
    rightVLay->setSpacing(10);

    mainHLay->addWidget(m_historyWidget);
    mainHLay->addLayout(rightVLay);
    mainHLay->setSpacing(10);

    int mainWidth = calcSize.width() + m_historyWidget->width() + 100;
    int mainHeight = m_historyWidget->height() + 50;
    setFixedSize(mainWidth, mainHeight);
}

void MainWindow::onButtonClicked(QChar ch)
{
    if (ch == 'C') {
        m_currentExpression->clear();
        return;
    }

    if (ch == '-' && m_currentExpression->text().isEmpty()) {
        m_currentExpression->insert(ch);
        return;
    }

    if (ch == '-' && !m_currentExpression->text().isEmpty()) {
        QString currentText = m_currentExpression->text();
        QChar lastChar = currentText[currentText.length() - 1];

        if (lastChar == '+' || lastChar == '-' || lastChar == '*' || lastChar == '/' || lastChar == '(') {
            m_currentExpression->insert(ch);
            return;
        }
    }

    if (ch == '.') {
        QString currentText = m_currentExpression->text();

        if (currentText.isEmpty()) {
            m_currentExpression->setText("0.");
            return;
        }

        QChar lastChar = currentText[currentText.length() - 1];
        if (lastChar == '+' || lastChar == '-' || lastChar == '*' || lastChar == '/' || lastChar == '(') {
            m_currentExpression->setText(currentText + "0.");
            return;
        }

        QString lastNumber;
        for (int i = currentText.length() - 1; i >= 0; i--) {
            QChar c = currentText[i];
            if (c.isDigit() || c == '.') {
                lastNumber.prepend(c);
            } else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')') {
                break;
            }
        }

        if (!lastNumber.contains('.')) {
            m_currentExpression->insert(ch);
        }
        return;
    }

    m_currentExpression->insert(ch);
}

void MainWindow::onEqualClicked()
{
    QString expression = m_currentExpression->text();
    if (!expression.isEmpty()) {
        QString result = m_calcWidget->getResult();
        QString historyItem = expression + " = " + result;
        m_historyWidget->addItem(historyItem);
        m_currentExpression->clear();
    }
}
