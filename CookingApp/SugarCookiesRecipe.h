/**
 * @file SugarCookiesRecipe.h
 * @brief Implementation of the Sugar Cookie recipe focusing on fat and protein structure. .
 *
 * @author Mahika Acharya
 * @version 04/16/2026
 */

#ifndef SUGARCOOKIESRECIPE_H
#define SUGARCOOKIESRECIPE_H

#include "Recipe.h"

/**
 * @brief A sugar cookie recipe focusing on the creaming method and fat/sugar structure.
 * It teaches how to balance butter, eggs and sugar to determine cake consistency.
 */
class SugarCookiesRecipe : public Recipe {

public:
    /**
     * @brief Constructor that initializes sugar cookies ingredients and sets thresholds based on the base ingredient..
     */
    SugarCookiesRecipe();

protected:
protected:
    QStringList examineInteractions(const QMap<QString, float>& inputs,
                                    const QMap<QString, float>& ratios,
                                    const QMap<QString, IngredientResult>& results) const override;
    QString decideOutcome(const QMap<QString, IngredientResult>& results,
                          const QStringList& warnings) const override;
};
#endif // SUGARCOOKIESRECIPE_H
