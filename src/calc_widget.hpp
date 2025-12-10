
#define CALC_WIDGET_HPP

#include <QWidget>
#include <QString>

class MathCore;

class CalcWidget : public QWidget
{
    Q_OBJECT

public:
    CalcWidget();
    QString getResult();

signals:
    void equalsClicked(QChar);
    void equalClicked();

private:
    MathCore* m_core;
    QString m_currNum;
    bool m_wasEqualPressed;
};

