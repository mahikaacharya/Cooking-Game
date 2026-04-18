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
    QString example = "<b>Target Weights for this Batch:</b><br>";
    QStringList parts;

    // We find the 'Base' weight first (e.g., 650g Flour)
    float baseWeight = 0.0f;
    for (const auto& ing : m_ingredients) {
        if (ing.getUnit() == "g") {
            baseWeight = ing.getExampleValue().toFloat();
            break;
        }
    }

    for (const auto& ing : m_ingredients) {
        if (ing.getUnit() == "g" || ing.getUnit() == "°F") {
            // Display absolute values for Flour, Heat, etc.
            parts << QString("• %1: %2 %3").arg(ing.getName(), ing.getExampleValue(), ing.getUnit());
        } else {
            // Convert % to grams for the user: (Percent / 100) * BaseWeight
            float percent = ing.getExampleValue().toFloat();
            float grams = (percent / 100.0f) * baseWeight;

            parts << QString("• %1: %2g (%3%)").arg(ing.getName(), QString::number(grams, 'f', 0), QString::number(percent));
        }
    }

    return example + parts.join("<br>");
}

Recipe::EvaluationResult Recipe::evaluate(QMap<QString, float> userInputs) const {
    EvaluationResult result;
    QStringList detailedFeedback;

    // 1. Identify the base weight for ratio calculation
    // Bread/Cookies/Cheesecake use Flour/Cream Cheese. Caramel uses Sugar. Vinaigrette uses Vinegar.
    float baseWeight = userInputs.value("Flour", 0.0f);
    if (baseWeight <= 0) baseWeight = userInputs.value("Cream Cheese", 0.0f);
    if (baseWeight <= 0) baseWeight = userInputs.value("Sugar", 0.0f);
    if (baseWeight <= 0) baseWeight = userInputs.value("Vinegar", 0.0f);

    // 2. Evaluate each ingredient
    for(const Ingredient& ingredient : m_ingredients) {
        float rawVal = userInputs.value(ingredient.getName(), 0.0f);
        float ratioOrWeight = 0.0f;

        // If it's the base ingredient, evaluate by absolute grams.
        // If it's a dependent ingredient, evaluate by percentage of base.
        if (ingredient.getName() == "Flour" || ingredient.getName() == "Cream Cheese" ||
            ingredient.getName() == "Sugar" || ingredient.getName() == "Vinegar") {
            ratioOrWeight = rawVal;
        } else {
            ratioOrWeight = (baseWeight > 0) ? (rawVal / baseWeight) * 100.0f : 0.0f;
        }

        IngredientResult ingResult = ingredient.evaluate(ratioOrWeight);
        result.ingredientResults[ingredient.getName()] = ingResult;

        // Add to the list of specific feedback for the final screen
        detailedFeedback << QString("<b>%1:</b> %2").arg(ingredient.getName(), ingResult.feedback);
    }

    // 3. Run high-level logic
    result.interactionWarnings = examineInteractions(userInputs, result.ingredientResults);

    // 4. Combine detailed feedback with the final outcome
    QString summaryOutcome = decideOutcome(result.ingredientResults, result.interactionWarnings);

    // Build the final multi-line string
    result.outcome = "<h3>" + summaryOutcome + "</h3><br>" +
                     detailedFeedback.join("<br>") +
                     "<br><br><b>Science Notes:</b><br>" +
                     (result.interactionWarnings.isEmpty()
                          ? "None."
                          : result.interactionWarnings.join("<br><br>"));

    return result;
}

QString Recipe::decideOutcome(const QMap<QString, IngredientResult>& results, const QStringList& warnings) const {
    bool allGood = true;
    for (const IngredientResult& res : results) {
        if (res.isCritical()) return "Critical failure! The chemical structure is broken.";
        if (res.level != Level::Good) allGood = false;
    }

    if (!warnings.isEmpty()) return "Functional, but check the science notes below.";

    if (allGood) return "Culinary Perfection! You've mastered the science of this recipe.";

    return "Success! You've produced an edible result.";
}

QStringList Recipe::examineInteractions(const QMap<QString, float>& inputs, const QMap<QString, IngredientResult>& results) const {
    return {}; // base class so has no interactions
}

std::vector<bool> Recipe::getIncludedIngredients() const {
    // Order matches your UI buttons
    std::vector<QString> uiOrder = {
        "Butter", "Cream", "Cream Cheese", "Eggs",
        "Flour", "Heat", "Mustard", "Oil", "Salt",
        "Sugar", "Vanilla Extract", "Water", "Mix",
        "Vinegar", "Yeast"
    };

    std::vector<bool> visibility(15, false); // 15 buttons total

    for(int i = 0; i < 15; i++) {
        for(const auto& ing : m_ingredients) {
            if(ing.getName() == uiOrder[i]) {
                visibility[i] = true;
                break;
            }
        }
    }
    visibility[12] = true; // Always show whisk
    return visibility;
}
