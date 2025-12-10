#include "math_core.hpp"
#include <iostream>
#include <QString>
#include <QLocale>

MathCore::MathCore(): m_firstNum(0.0),
    m_secondNum(0.0),
    m_result(0.0),
    m_operation(MathOperation::UNKNOWN)
{
}

void MathCore::setFirstNum(double num)
{
    m_firstNum = num;
}

void MathCore::setOperation(QChar ch)
{
    switch (ch.toLatin1())
    {
    case '+':
        m_operation = MathOperation::PLUS;
        break;
    case '-':
        m_operation = MathOperation::MINUS;
        break;
    case '*':
        m_operation = MathOperation::MULT;
        break;
    case '/':
        m_operation = MathOperation::DIV;
        break;
    default:
        m_operation = MathOperation::UNKNOWN;
    }
}

void MathCore::calculate(double num)
{
    m_secondNum = num;

    switch (m_operation)
    {
    case PLUS:
        m_result = m_firstNum + m_secondNum;
        break;
    case MINUS:
        m_result = m_firstNum - m_secondNum;
        break;
    case MULT:
        m_result = m_firstNum * m_secondNum;
        break;
    case DIV:
        if (m_secondNum != 0.0) {
            m_result = m_firstNum / m_secondNum;
        } else {
            m_result = 0.0;
        }
        break;
    default:
        m_result = 0.0;
    }
    std::cout << "Result: " << m_result << std::endl;
}

QString MathCore::getResult()
{
    QString resultStr = QString::number(m_result, 'f', 6);


    while (resultStr.contains('.') && (resultStr.endsWith('0') || resultStr.endsWith('.'))) {
        if (resultStr.endsWith('.')) {
            resultStr.chop(1);
            break;
        }
        resultStr.chop(1);
    }

    m_firstNum = 0.0;
    m_secondNum = 0.0;
    m_operation = MathOperation::UNKNOWN;

    return resultStr;
}
