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
    QStringList examineInteractions(const QMap<QString, float>& inputs,
                                    const QMap<QString, float>& ratios,
                                    const QMap<QString, IngredientResult>& results) const override;
    QString decideOutcome(const QMap<QString, IngredientResult>& results,
                          const QStringList& warnings) const override;
};

#endif // CHEESECAKERECIPE_H
