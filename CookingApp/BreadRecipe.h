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
    /**
     * @brief Evaluates bread related outcomes.
     * @param results Map of ingredient level results.
     * @param warnings List of the interaction issues.
     * @return Summary of the baking result.
     */
    QString decideOutcome(const QMap<QString, IngredientResult>& results,
                                  const QStringList& warnings) const override;

    /**
     * @brief Examines interactions like salt inhibiting yeast or high hydration.
     * @param inputs Raw weights inputted by user.
     * @param results Classified levels used to identify chemistry conflict.
     * @return List of warnings specific to the bread chemistry.
     */
    QStringList examineInteractions(const QMap<QString, float>& inputs,
                                    const QMap<QString, IngredientResult>& results) const override;
};
#endif // BREADRECIPE_H
