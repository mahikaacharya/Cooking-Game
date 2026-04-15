/**
 * @file CaramelRecipe.h
 * @brief Implementation of a Caramel recipe that focuses on thermal decomposition of sugar.
 *
 * @author Mahika Acharya
 * @version 04/14/2026
 */

#ifndef CARAMELRECIPE_H
#define CARAMELRECIPE_H

#include "Recipe.h"

/**
 * @brief A caramel recipe that teaches the stages of sugar cooking based on temperature and fat addition.
 */
class CaramelRecipe : public Recipe {

public:
    /**
     * @brief Constructor initializing sugar, cream, butter and a heat parameter.
     */
    CaramelRecipe();

protected:
    /**
     * @brief Evaluates the result based on the final temperature.
     * @param results Includes the hear parameter classificaton.
     * @param warnings Warnings about the dangers of high heat and cream expansion.
     * @return The resulting state of caramel sauce or candy.
     */
    QString decideOutcome(const QMap<QString, IngredientResult>& results,
                          const QStringList& warnings) const override;

    /**
     * @brief Examines how the head levels interact with the amount of cream to determine viscosity.
     * @param inputs Raw weights inputted by user.
     * @param results Classification of ingredient levels.
     * @return Feedback on the flavor, color and safety of the process.
     */
    QStringList examineInteractions(const QMap<QString, float>& inputs,
                                    const QMap<QString, IngredientResult>& results) const override;
};

#endif // CARAMELRECIPE_H
