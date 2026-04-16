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

QString Recipe::getExampleRecipe() const {
    QString example = "Ingredients needed: ";
    QStringList parts;

    for (const auto& ing : m_ingredients) {
        // This builds a string like "Flour (500g), Water (65%)"
        parts << QString("%1 (%2)").arg(ing.getName(), ing.getUnit());
    }

    return parts.join(", ");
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

std::vector<bool> Recipe::getIncludedIngredients() const {
    // Order matches your UI buttons: Flour, Yeast, Butter, Cream, CreamCheese, etc.
    std::vector<QString> uiOrder = {
        "Flour", "Yeast", "Butter", "Cream", "Cream Cheese", "Egg",
        "Sugar", "Mustard", "Oil", "Salt", "Vanilla", "Water", "Vinegar"
    };

    std::vector<bool> visibility(15, false); // 15 buttons total

    for(int i = 0; i < uiOrder.size(); ++i) {
        for(const auto& ing : m_ingredients) {
            if(ing.getName() == uiOrder[i]) {
                visibility[i] = true;
                break;
            }
        }
    }
    visibility[13] = true; // Always show Whisk/Mix
    visibility[14] = true; // Always show Heat
    return visibility;
}
