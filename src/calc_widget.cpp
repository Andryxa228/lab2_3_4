#include "calc_widget.hpp"
#include "math_core.hpp"
#include <QGridLayout>
#include <QPushButton>
#include <QMessageBox>
#include <QLocale>

CalcWidget::CalcWidget() :
    m_core(new MathCore()),
    m_currNum(QString()),
    m_wasEqualPressed(false)
{
    const QSize widgetSize(340, 400);
    const QSize buttonSize(60, 60);

    QVector<QString> topButtons{"C", "+", "-", "*", "/"};
    QVector<QString> digits{"1", "2", "3", "4", "5", "6", "7", "8", "9"};
    QVector<QString> signs{"="};

    QGridLayout* mainLay = new QGridLayout();
    setLayout(mainLay);
    setFixedSize(widgetSize);


    for (int col = 0; col < 5; col++) {
        QPushButton* button = new QPushButton(topButtons[col], this);
        button->setFixedSize(buttonSize);
        mainLay->addWidget(button, 0, col);

        if (col == 0) {
            connect(button, &QPushButton::clicked, [this]() {
                m_currNum.clear();
                m_wasEqualPressed = false;
                m_core->getResult();
                emit equalsClicked('C');
            });
        }
        else if (col == 1) {
            connect(button, &QPushButton::clicked, [this]() {
                if (m_wasEqualPressed) {
                    m_wasEqualPressed = false;
                }

                if (m_currNum.isEmpty()) {
                    QMessageBox::warning(this, "Ошибка", "Введите число перед операцией");
                    return;
                }
                m_core->setFirstNum(m_currNum.toDouble());
                m_core->setOperation('+');
                emit equalsClicked('+');
                m_currNum.clear();
            });
        }
        else if (col == 2) {
            connect(button, &QPushButton::clicked, [this]() {
                if (m_wasEqualPressed) {
                    m_wasEqualPressed = false;
                }

                if (m_currNum.isEmpty()) {
                    m_currNum = "-";
                    emit equalsClicked('-');
                } else {
                    m_core->setFirstNum(m_currNum.toDouble());
                    m_core->setOperation('-');
                    emit equalsClicked('-');
                    m_currNum.clear();
                }
            });
        }
        else if (col == 3) {
            connect(button, &QPushButton::clicked, [this]() {
                if (m_wasEqualPressed) {
                    m_wasEqualPressed = false;
                }

                if (m_currNum.isEmpty()) {
                    QMessageBox::warning(this, "Ошибка", "Введите число перед операцией");
                    return;
                }
                m_core->setFirstNum(m_currNum.toDouble());
                m_core->setOperation('*');
                emit equalsClicked('*');
                m_currNum.clear();
            });
        }
        else if (col == 4) {
            connect(button, &QPushButton::clicked, [this]() {
                if (m_wasEqualPressed) {
                    m_wasEqualPressed = false;
                }

                if (m_currNum.isEmpty()) {
                    QMessageBox::warning(this, "Ошибка", "Введите число перед операцией");
                    return;
                }
                m_core->setFirstNum(m_currNum.toDouble());
                m_core->setOperation('/');
                emit equalsClicked('/');
                m_currNum.clear();
            });
        }
    }


    for (int col = 0; col < 3; col++) {
        QPushButton* button = new QPushButton(digits.takeFirst(), this);
        button->setFixedSize(buttonSize);
        mainLay->addWidget(button, 1, col);

        connect(button, &QPushButton::clicked, [this, button]() {
            if (m_wasEqualPressed) {
                m_currNum.clear();
                m_wasEqualPressed = false;
            }

            m_currNum += button->text();
            emit equalsClicked(button->text().at(0));
        });
    }

    QPushButton* eqButton = new QPushButton(signs.takeFirst(), this);
    eqButton->setFixedSize(buttonSize.width(), buttonSize.height() * 2 + 10);
    mainLay->addWidget(eqButton, 1, 3, 2, 1);

    connect(eqButton, &QPushButton::clicked, [this]() {
        if (m_currNum.isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Введите второе число");
            return;
        }

        m_core->calculate(m_currNum.toDouble());
        QString result = m_core->getResult();
        m_currNum = result;
        m_wasEqualPressed = true;

        emit equalsClicked('=');
        emit equalClicked();
    });


    for (int col = 0; col < 3; col++) {
        QPushButton* button = new QPushButton(digits.takeFirst(), this);
        button->setFixedSize(buttonSize);
        mainLay->addWidget(button, 2, col);

        connect(button, &QPushButton::clicked, [this, button]() {
            if (m_wasEqualPressed) {
                m_currNum.clear();
                m_wasEqualPressed = false;
            }

            m_currNum += button->text();
            emit equalsClicked(button->text().at(0));
        });
    }


    for (int col = 0; col < 3; col++) {
        QPushButton* button = new QPushButton(digits.takeFirst(), this);
        button->setFixedSize(buttonSize);
        mainLay->addWidget(button, 3, col);

        connect(button, &QPushButton::clicked, [this, button]() {
            if (m_wasEqualPressed) {
                m_currNum.clear();
                m_wasEqualPressed = false;
            }

            m_currNum += button->text();
            emit equalsClicked(button->text().at(0));
        });
    }

    QPushButton* dotButton = new QPushButton(".", this);
    dotButton->setFixedSize(buttonSize);
    mainLay->addWidget(dotButton, 3, 3);

    connect(dotButton, &QPushButton::clicked, [this]() {
        if (m_wasEqualPressed) {
            m_currNum.clear();
            m_wasEqualPressed = false;
        }

        if (!m_currNum.contains('.')) {
            m_currNum += ".";
            emit equalsClicked('.');
        }
    });

    QPushButton* zeroButton = new QPushButton("0", this);
    zeroButton->setFixedSize(buttonSize.width() * 4 + 30, buttonSize.height());
    mainLay->addWidget(zeroButton, 4, 0, 1, 5);

    connect(zeroButton, &QPushButton::clicked, [this]() {
        if (m_wasEqualPressed) {
            m_currNum.clear();
            m_wasEqualPressed = false;
        }

        m_currNum += "0";
        emit equalsClicked('0');
    });

    show();
}

QString CalcWidget::getResult()
{
    return m_currNum;
}
