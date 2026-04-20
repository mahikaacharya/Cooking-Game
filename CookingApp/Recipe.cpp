/**
 * @file Recipe.cpp
 * @brief Contains the logic for processing user inputs, converting units,
 * and synthesizing scientific feedback into a final user-facing report.
 *
 * @author Mahika Acharya
 * @version 04/19/2026
 */

#include "Recipe.h"

// Constructs new Recipe
Recipe::Recipe(QString name, QString scienceTopic)
    : m_name(name), m_scienceTopic(scienceTopic) {}

// Adds ingredient
void Recipe::addIngredient(const Ingredient& ingredient)
{
    m_ingredients.append(ingredient);
}

// Gets name of recipe
QString Recipe::getName() const
{
    return m_name;
}

// Gets scientific topic/background
QString Recipe::getScienceTopic() const
{
    return m_scienceTopic;
}

// Gets list of ingredients with this recipe
QList<Ingredient> Recipe::getIngredients() const
{
    return m_ingredients;
}

//Gets target recipe for UI
QString Recipe::getExampleRecipe() const
{
    QString example = "<b>Target Weights for this Batch:</b><br>";
    QStringList parts;

    // Identify the base weight to scale ratios
    float baseWeight = 0.0f;
    for (const auto& ing : m_ingredients) {
        if (ing.getUnit() == "g") {
            baseWeight = ing.getExampleValue().toFloat();
            break;
        }
    }

    // Build list, converting percentages to grams for clarity
    for (const auto& ing : m_ingredients) {
        if (ing.getUnit() == "g" || ing.getUnit() == "°F") {
            parts << QString("• %1: %2%3").arg(ing.getName(), ing.getExampleValue(), ing.getUnit());
        } else {
            float percent = ing.getExampleValue().toFloat();
            float grams = (percent / 100.0f) * baseWeight;

            parts << QString("• %1: %2g").arg(ing.getName(), QString::number(grams, 'f', 0));
        }
    }

    return example + parts.join("<br>");
}

// Core evaluation for simulation
Recipe::EvaluationResult Recipe::evaluate(QMap<QString, float> userInputs) const
{
    EvaluationResult result;
    QStringList detailedFeedback;

    QMap<QString, float> ratios;

    for (const Ingredient& ingredient : m_ingredients) {
        float rawVal = userInputs.value(ingredient.getName(), 0.0f);

        ratios[ingredient.getName()] = rawVal;

        IngredientResult ingResult;

        // Prevents ghost data by checking if user actually added component
        if (rawVal <= 0.1f) {
            ingResult.level    = Level::CriticalLow;
            ingResult.feedback = "Missing: This component was not added.";
        } else {
            ingResult = ingredient.evaluate(rawVal);
        }

        result.ingredientResults[ingredient.getName()] = ingResult;

        // UI label formatting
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

    // final UI string construction
    result.interactionWarnings = examineInteractions(userInputs, ratios, result.ingredientResults);
    QString summaryOutcome = decideOutcome(result.ingredientResults, result.interactionWarnings);

    result.outcome = "<h3>" + summaryOutcome + "</h3>" +
                     "<b>Ingredient Breakdown:</b><br>" +
                     detailedFeedback.join("<br>") +
                     "<br><br><b>Science Notes:</b><br>" +
                     (result.interactionWarnings.isEmpty()
                          ? "None."
                          : "• " + result.interactionWarnings.join("<br>• "));

    return result;;
}

// Determines overall success of the dish
QString Recipe::decideOutcome(const QMap<QString, IngredientResult>& results, const QStringList& warnings) const
{
    bool allGood = true;
    for (const IngredientResult& res : results) {
        if (res.isCritical()){
            return "Critical failure! The chemical structure is broken.";
        }
        if (res.level != Level::Good) {

            allGood = false;
        }
    }

    if (!warnings.isEmpty()){
        return "Functional, but check the science notes below.";
    }

    if (allGood) {
        return "Culinary Perfection! You've mastered the science of this recipe.";
    }

    return "Success! You've produced an edible result.";
}

// Interaction logic
QStringList Recipe::examineInteractions(const QMap<QString, float>& inputs,
                                        const QMap<QString, float>& ratios,
                                        const QMap<QString, IngredientResult>& results) const
{
    return {};
}

// Generates visibility bitmask for the UI
std::vector<bool> Recipe::getIncludedIngredients() const
{
    std::vector<QString> uiOrder = {
        "Butter", "Cream", "Cream Cheese", "Eggs",
        "Flour", "Heat", "Mustard", "Oil", "Salt",
        "Sugar", "Vanilla Extract", "Water", "Mix",
        "Vinegar", "Yeast"
    };

    std::vector<bool> visibility(15, false);

    for(int i = 0; i < 15; i++) {
        for(const auto& ing : m_ingredients) {
            if(ing.getName() == uiOrder[i]) {
                visibility[i] = true;
                break;
            }
        }
    }

    visibility[12] = true;
    return visibility;
}
