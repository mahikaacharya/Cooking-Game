#include "Recipe.h"

Recipe::Recipe(QString name, QString scienceTopic)
    : m_name(name), m_scienceTopic(scienceTopic) {}

void Recipe::addIngredient(const Ingredient& ingredient) {
    m_ingredients.append(ingredient);
}

QString Recipe::getName() const {
    return m_name;
}

QString Recipe::getScienceTopic() const {
    return m_scienceTopic;
}

QList<Ingredient> Recipe::getIncredients() const {
    return m_ingredients;
}

Recipe::EvaluationResult Recipe::evaluate(QMap<QString, float> userInputs) const {
    EvaluationResult result;

    for(const Ingredient& ingredient : m_ingredients) {
        float val = userInputs.value(ingredient.getName(), 0.0f);
        result.ingredientResults[ingredient.getName()] = ingredient.evaluate(val);
    }

    result.interactionWarnings = examineInteractions(userInputs, result.ingredientResults);
    result.outcome = decideOutcome(result.ingredientResults, result.interactionWarnings);
    return result;
}

QString Recipe::decideOutcome(const QMap<QString, IngredientResult>& results, const QStringList& warnings) const {
    for (const IngredientResult& result : results) {
        if (result.isCritical()){
            return "Critical failure! Check your ingredient ratios.";
        }
    }

    return "Looks good!";
}

QStringList Recipe::examineInteractions(const QMap<QString, float>& inputs, const QMap<QString, IngredientResult>& results) const {
    return {}; // base class so has no interactions
}
