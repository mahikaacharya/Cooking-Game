/**
 * @file CheesecakeRecipe.h
 * @brief Implementation of a cheesecake recipe focused on protein coagulation and fat density.
 *
 * @author Mahika Acharya
 * @version 04/14/2026
 */

#ifndef CHEESECAKERECIPE_H
#define CHEESECAKERECIPE_H

#include "Recipe.h"

/**
 * @brief A cheesecake recipe challenge teaching how eggs set a custard and how sugar interfers with protein bonding.
 */
class CheesecakeRecipe : public Recipe {

public:
    /**
     * @brief Constructor initializing cream cheese, sugar, cream and eggs.
     */
    CheesecakeRecipe();

protected:
    /**
     * @brief Evaluates the final state of the cake.
     * @param results Levels for eggs and cream cheese.
     * @param warnings Warnings for high sugar or low protein.
     * @return Summary of the cheesecakes structural integrity.
     */
    QString decideOutcome(const QMap<QString, IngredientResult>& results,
                          const QStringList& warnings) const override;

    /**
     * @brief Examines the interaction between the ingredients.
     * @param inputs The users weight choices.
     * @param results Used to see if the sugar is preventing the eggs from setting.
     * @return Feedback on the coagulation process.
     */
    QStringList examineInteractions(const QMap<QString, float>& inputs,
                                    const QMap<QString, IngredientResult>& results) const override;
};

#endif // CHEESECAKERECIPE_H
