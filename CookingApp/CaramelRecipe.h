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
protected:
    QStringList examineInteractions(const QMap<QString, float>& inputs,
                                    const QMap<QString, float>& ratios,
                                    const QMap<QString, IngredientResult>& results) const override;
    QString decideOutcome(const QMap<QString, IngredientResult>& results,
                          const QStringList& warnings) const override;
};

#endif // CARAMELRECIPE_H
