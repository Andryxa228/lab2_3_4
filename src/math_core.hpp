
#define MATH_CORE_HPP

#include <QObject>
#include <QString>

class MathCore : public QObject
{
    Q_OBJECT
public:
    MathCore();
    QString getResult();

public slots:
    void setFirstNum(double num);
    void setOperation(QChar ch);
    void calculate(double num);

private:
    enum MathOperation
    {
        UNKNOWN = 0,
        PLUS,
        MINUS,
        MULT,
        DIV
    };

    double m_firstNum;
    double m_secondNum;
    double m_result;
    MathOperation m_operation;
};
