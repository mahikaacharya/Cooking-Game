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
    /**
     * @brief Determines if the cookie sets properly or becomes a mess.
     * @param results Map of ingredient level results.
     * @param warnings List of structural warnings found.
     * @return Summary of the cookies final texture.
     */
    QString decideOutcome(const QMap<QString, IngredientResult>& results,
                          const QStringList& warnings) const override;

    /**
     * @brief Examines the interactions such as binding and spread.
     * @param inputs The weigts inputed by the user.
     * @param results The classified levels used to check chemistry conflicts.
     * @return A list of feedback regarding the dough's behavior.
     */
    QStringList examineInteractions(const QMap<QString, float>& inputs,
                                    const QMap<QString, IngredientResult>& results) const override;
};
#endif // SUGARCOOKIESRECIPE_H
