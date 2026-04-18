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
protected:
    QStringList examineInteractions(const QMap<QString, float>& inputs,
                                    const QMap<QString, float>& ratios,
                                    const QMap<QString, IngredientResult>& results) const override;
    QString decideOutcome(const QMap<QString, IngredientResult>& results,
                          const QStringList& warnings) const override;
};

#endif // VINAIGRETTERECIPE_H
