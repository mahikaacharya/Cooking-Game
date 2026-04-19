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

    // 1. Find the 'Base' weight (Flour, Cream Cheese, etc.)
    float baseWeight = 0.0f;
    for (const auto& ing : m_ingredients) {
        if (ing.getUnit() == "g") {
            baseWeight = ing.getExampleValue().toFloat();
            break;
        }
    }

    // 2. Build the list without the percent text
    for (const auto& ing : m_ingredients) {
        if (ing.getUnit() == "g" || ing.getUnit() == "°F") {
            // Absolute values: "Flour: 500g" or "Heat: 345°F"
            parts << QString("• %1: %2%3").arg(ing.getName(), ing.getExampleValue(), ing.getUnit());
        } else {
            // Percent-based ingredients: Convert to grams and hide the %
            float percent = ing.getExampleValue().toFloat();
            float grams = (percent / 100.0f) * baseWeight;

            // Removed (%3%) from the format string below
            parts << QString("• %1: %2g").arg(ing.getName(), QString::number(grams, 'f', 0));
        }
    }

    return example + parts.join("<br>");
}

Recipe::EvaluationResult Recipe::evaluate(QMap<QString, float> userInputs) const {
    EvaluationResult result;
    QStringList detailedFeedback;

    QMap<QString, float> ratios;

    for (const Ingredient& ingredient : m_ingredients) {
        float rawVal = userInputs.value(ingredient.getName(), 0.0f);

        // No conversion — evaluate raw grams directly
        ratios[ingredient.getName()] = rawVal;

        IngredientResult ingResult;
        if (rawVal <= 0.1f) {
            ingResult.level    = Level::CriticalLow;
            ingResult.feedback = "Missing: This component was not added.";
        } else {
            ingResult = ingredient.evaluate(rawVal);
        }

        result.ingredientResults[ingredient.getName()] = ingResult;

        QString levelLabel;
        switch (ingResult.level) {
        case Level::CriticalLow:  levelLabel = "⚠ Missing/Crit Low"; break;
        case Level::Low:          levelLabel = "↓ Low";              break;
        case Level::Good:         levelLabel = "✓ Good";             break;
        case Level::High:         levelLabel = "↑ High";             break;
        case Level::CriticalHigh: levelLabel = "⚠ Critical High";   break;
        }
        detailedFeedback << QString("<b>%1</b> [%2]: %3")
                                .arg(ingredient.getName(), levelLabel, ingResult.feedback);
    }

    result.interactionWarnings = examineInteractions(userInputs, ratios, result.ingredientResults);
    QString summaryOutcome = decideOutcome(result.ingredientResults, result.interactionWarnings);

    QStringList uniqueWarnings;
    QSet<QString> seen;
    for (const QString& w : result.interactionWarnings) {
        if (!seen.contains(w)) {
            seen.insert(w);
            uniqueWarnings.append(w);
        }
    }
    result.interactionWarnings = uniqueWarnings;

    result.outcome = "<h3>" + summaryOutcome + "</h3>" +
                     "<b>Ingredient Breakdown:</b><br>" +
                     detailedFeedback.join("<br>") +
                     "<br><br><b>Science Notes:</b><br>" +
                     (uniqueWarnings.isEmpty()
                          ? "None."
                          : "• " + uniqueWarnings.join("<br>• "));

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

QStringList Recipe::examineInteractions(const QMap<QString, float>& inputs,
                                        const QMap<QString, float>& ratios,
                                        const QMap<QString, IngredientResult>& results) const {
    return {};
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
