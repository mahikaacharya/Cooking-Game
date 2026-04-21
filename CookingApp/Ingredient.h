/**
 * @file Ingredient.h
 * @brief Declaration of the Ingredient class which represents a single recipe component.
 *
 * @author Mahika Acharya
 * @version 04.14.2026
 */

#ifndef INGREDIENT_H
#define INGREDIENT_H

#include "RecipeData.h"
#include <QString>
#include <QMap>

/**
 * @brief Manages the ingredients data, thresholds and its scientific feedback.
 */
class Ingredient {

public:
    /**
     * @brief Constructs a culinary ingredient.
     * @param name Name of the ingredient.
     * @param unit Displays the unit.
     * @param thresholds The ratio boundaries for the ingredient.
     * @param feedback Links levels to specific scientific using a Map.
     */
    Ingredient(QString name, QString unit, QString example, Thresholds thresholds, QMap<Level, QString> feedback);

    /**
     * @brief Gets the display name of the ingredient.
     * @return Name of the ingredient.
     */
    QString getName() const;

    /**
     * @brief Gets the measurement unit.
     * @return The measurement unit.
     */
    QString getUnit() const;

    /**
     * @brief Gets the example value.
     * @return The example value
     */
    QString getExampleValue() const;

    /**
     * @brief Classifies a given ratio into an IngredientResult.
     * @param ratio The ratio calculated by Ingredient Weight / Base Weight
     * @return the result containing the Level and the associated feedback
     */
    IngredientResult evaluate(float ratio) const;

private:
    /**
     * @brief The display name of the ingredient.
     */
    QString m_name;

    /**
     * @brief The measurement unit used for the UI and calculations.
     */
    QString m_unit;

    /**
     * @brief The percentage based boundaries used to determine ingredients state.
     */
    Thresholds m_thresholds;

    /**
     * @brief Provides the "why" behind the results shown to user.
     */
    QMap<Level, QString> m_feedback;

    /**
     * @brief The example recipe value for this ingredient
     */
    QString m_exampleValue;
};

#endif // INGREDIENT_H
