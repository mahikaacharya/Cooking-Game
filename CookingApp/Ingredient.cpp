/**
 * @file Ingredient.cpp
 * @brief This class handles the classification of raw inputs or ratios into
 * levels based on predefined scientific thresholds.
 *
 * @author Mahika Acharya
 * @version 04.19.2026
 */

#include "Ingredient.h"

/**
 * @brief Constructs an Ingredient object.
 * @param name Display name of the ingredient.
 * @param unit Measurement unit.
 * @param exampleValue A standard target value for UI reference.
 * @param thresholds A Thresholds struct defining the boundaries for each Level.
 * @param feedback A map linking each Level to its scientific explanation string.
 */
Ingredient::Ingredient(QString name, QString unit, QString exampleValue, Thresholds thresholds, QMap<Level, QString> feedback):
    m_name(name), m_unit(unit), m_thresholds(thresholds), m_feedback(feedback), m_exampleValue(exampleValue) {}

/**
 * @brief Gets the name of the ingredient.
 * @return QString The ingredient name.
 */
QString Ingredient::getName() const
{
    return m_name;
}

/**
 * @brief Gets the unit of measurement.
 * @return QString The unit string.
 */
QString Ingredient::getUnit() const
{
    return m_unit;
}

/**
 * @brief Gets the target example value.
 * @return QString The example value string.
 */
QString Ingredient::getExampleValue() const
{
    return m_exampleValue;
}

/**
 * @brief Classifies a given ratio or weight into a level state.
 * @param ratio The calculated Baker's Percentage or raw gram weight to check.
 * @return IngredientResult A struct containing the resulting Level and feedback string.
 */
IngredientResult Ingredient::evaluate(float ratio) const
{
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
