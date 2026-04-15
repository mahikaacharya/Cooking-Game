/**
 * @file VinaigretteRecipe.h
 * @brief Implementation of a Vinaigrette recipe focusing on the science of emulsification.
 *
 * @author Mahika Acharya
 * @version 04/14/2026
 */

#ifndef VINAIGRETTERECIPE_H
#define VINAIGRETTERECIPE_H

#include "Recipe.h"

/**
 * @brief A recipe teaching how mustard acts a bridge between polar (vinegar) and non-polar (oil) molecules.
 */
class VinaigretteRecipe : public Recipe {

public:
    /**
     * @brief Constructor initalizing vinegar, oil, salt and the emulsifier mustard.
     */
    VinaigretteRecipe();

protected:
    /**
     * @brief Evaluates if the dressing is stable, broken or too harsh.
     * @param results Ingredient reuslts that check the mustard ratio.
     * @param warnings Warnings about lack of emulsifier.
     * @return An outcome describing the stability of the mixture.
     */
    QString decideOutcome(const QMap<QString, IngredientResult>& results,
                          const QStringList& warnings) const override;

    /**
     * @brief Checks if the oil-vinegar ratio is correct and if enough mustard is there to prevent separation.
     * @param inputs Raw weights inputted by user.
     * @param results Levels used to identify separation physics.
     * @return Feedback on stability of emulsion.
     */
    QStringList examineInteractions(const QMap<QString, float>& inputs,
                                    const QMap<QString, IngredientResult>& results) const override;
};

#endif // VINAIGRETTERECIPE_H
