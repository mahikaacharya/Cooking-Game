#include "Ingredient.h"

Ingredient::Ingredient(QString name, QString unit, QString exampleValue, Thresholds thresholds, QMap<Level, QString> feedback):
    m_name(name), m_unit(unit), m_thresholds(thresholds), m_feedback(feedback), m_exampleValue(exampleValue) {}

QString Ingredient::getName() const {
    return m_name;
}

QString Ingredient::getUnit() const {
    return m_unit;
}

QString Ingredient::getExampleValue() const {
    return m_exampleValue;
}

IngredientResult Ingredient::evaluate(float ratio) const {
    Level level;

    if (ratio < m_thresholds.critLow) {
        level = Level::CriticalLow;
    } else if (ratio < m_thresholds.low) {
        level = Level::Low;
    } else if (ratio < m_thresholds.high) {
        level = Level::Good;
    } else if (ratio < m_thresholds.critHigh) {
        level = Level::High;
    } else {
        level = Level::CriticalHigh;
    }

    return {level, m_feedback.value(level, "No scientific data for this ratio.")};
}

