/**
 * @file BreadRecipe.h
 * @brief Specific implementation for a yeast-based bread recipe.
 *
 * @author Mahika Acharya
 * @version 04/14/2025
 */

#ifndef BREADRECIPE_H
#define BREADRECIPE_H

#include "Recipe.h"

/**
 * @brief A recipe for bread focused on hydration, fermentation and salt inhibition.
 */
class BreadRecipe : public Recipe {

public:
    /**
     * @brief Constructor that initialized bread related ingredients and thresholds.
     */
    BreadRecipe();

protected:
protected:
    QStringList examineInteractions(const QMap<QString, float>& inputs,
                                    const QMap<QString, float>& ratios,
                                    const QMap<QString, IngredientResult>& results) const override;
    QString decideOutcome(const QMap<QString, IngredientResult>& results,
                          const QStringList& warnings) const override;
};
#endif // BREADRECIPE_H
