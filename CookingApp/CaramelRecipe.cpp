/**
 * @file CaramelRecipe.cpp
 * @brief Simulates the process of caramelization, seing how sugar reacts
 * to high heat and how the addition of fats and dairy creates a stable sauce or candy.
 *
 * @author Mahika Acharya
 * @version 04/19/2026
 */

#include "CaramelRecipe.h"

QString scienceCaramel = "Caramel is a range of food ingredients made by heating sugars "
                         "to high temperatures. It is used as a flavoring in puddings and"
                         " desserts, as a filling in bonbons or candy bars, as a topping "
                         "for ice cream and custard, and as a colorant commonly used in drinks."
                         "\n\nThe process of caramelization primarily consists of heating sugars "
                         "slowly to around 170 °C (340 °F). As the sugar heats, the molecules "
                         "break down and re-form into compounds with a characteristic colour "
                         "and flavour.\n\nFrom Wikipedia.";

// Constructor for CaramelRecipe
CaramelRecipe::CaramelRecipe() : Recipe("Caramel", scienceCaramel)
{

    addIngredient(Ingredient("Sugar", "g", "200",
                             {100.0f, 100.0f, 800.0f, 800.0f},
                             {
                                 {Level::CriticalLow,  "Under 100g: too little to caramelize properly."},
                                 {Level::Low,          "Small batch."},
                                 {Level::Good,         "100-800g: good amount for caramel."},
                                 {Level::High,         "Large batch, watch your pot size."},
                                 {Level::CriticalHigh, "Over 800g: exceeds most large pots. Critical failure."}
                             }));

    addIngredient(Ingredient("Cream", "g", "120",
                             {0.1f, 30.0f, 150.0f, 200.0f},
                             {
                                 {Level::CriticalLow,  "No cream: just hard candy, not sauce."},
                                 {Level::Low,          "Under 30g: very thick, too rich."},
                                 {Level::Good,         "30-150g: nice thick sauce."},
                                 {Level::High,         "150-200g: thin caramel sauce, still tasty."},
                                 {Level::CriticalHigh, "Over 200g: too thin, ruins flavor. Critical failure."}
                             }));

    addIngredient(Ingredient("Butter", "g", "80",
                             {0.1f, 10.0f, 100.0f, 130.0f},
                             {
                                 {Level::CriticalLow,  "No butter: too brittle, not rich."},
                                 {Level::Low,          "Under 10g: thin, not rich flavor."},
                                 {Level::Good,         "10-100g: rich, well-rounded caramel."},
                                 {Level::High,         "100-130g: still good."},
                                 {Level::CriticalHigh, "Over 130g: too oily, will separate. Critical failure."}
                             }));

    addIngredient(Ingredient("Heat", "°F", "345",
                             {320.0f, 340.0f, 350.0f, 350.0f},
                             {
                                 {Level::CriticalLow,  "Below 320°F: sugar stays a powder, won't caramelize."},
                                 {Level::Low,          "320-340°F: thin, watery, weak flavor."},
                                 {Level::Good,         "340-350°F: perfect color and flavor development."},
                                 {Level::High,         "Right at the edge, watch carefully."},
                                 {Level::CriticalHigh, "Over 350°F: burnt sugar. Critical failure."}
                             }));
}

// Analyzes interactions between reactants and energy
QStringList CaramelRecipe::examineInteractions(const QMap<QString, float>& inputs,
                                               const QMap<QString, float>& ratios,
                                               const QMap<QString, IngredientResult>& results) const
{
    QStringList warnings;

    float sugarRaw  = inputs.value("Sugar",  0.0f);
    float creamRaw  = inputs.value("Cream",  0.0f);
    float butterRaw = inputs.value("Butter", 0.0f);
    float heatRaw   = inputs.value("Heat",   0.0f);

    float cream  = ratios.value("Cream",  0.0f);
    float butter = ratios.value("Butter", 0.0f);
    float heat   = ratios.value("Heat",   0.0f);

    int presentCount = 0;
    if (sugarRaw  > 0) {
        presentCount++;
    }
    if (creamRaw  > 0) {
        presentCount++;
    }
    if (butterRaw > 0) {
        presentCount++;
    }
    if (heatRaw   > 0) {
        presentCount++;
    }

    if (presentCount == 0) {
        warnings << "The bowl is empty! Caramelization starts with sugar and high heat.";
        return warnings;
    }

    if (presentCount == 1) {
        if (sugarRaw > 0.1f) {
            warnings << "You have sugar, but no energy. Without applying Heat, the sugar molecules "
                        "will not undergo thermal decomposition to create caramel compounds.";
        } else if (creamRaw > 0.1f) {
            warnings << "You are currently just warming up dairy. Caramel requires sugar as the "
                        "primary reactant for the browning reaction.";
        } else {
            warnings << "Caramel requires sugar as the primary reactant. Please add sugar to the pot!";
        }
        return warnings;
    }

    // Missing ingredient warnings
    if (sugarRaw > 0.1f && heatRaw <= 0.1f) {
        warnings << "No heat: sugar won't caramelize without heat. You just have sugar sitting in a pot.";
    } else if (heatRaw > 0.1f && sugarRaw <= 0.1f) {
        warnings << "No sugar: there's nothing to caramelize. Heat alone produces no caramel.";
    }

    if (sugarRaw > 0.1f && heatRaw > 0.1f && creamRaw <= 0.1f) {
        warnings << "No cream: caramelized sugar without cream is just hard candy, not a sauce.";
    }
    if (sugarRaw > 0.1f && heatRaw > 0.1f && butterRaw <= 0.1f) {
        warnings << "No butter: caramel without butter will be thin and lack rich flavor.";
    }

    // Heat interactions
    if (heatRaw <= 0.1f) {
        // - some code -
    } else if (heat > 350.0f && creamRaw > 0.1f && cream < 30.0f && butterRaw > 0.1f && butter < 10.0f) {
        warnings << "Burnt sugar + low cream + low butter: nothing to rescue this. All three factors point to failure.";
    } else if (heat > 350.0f && creamRaw > 0.1f && cream < 30.0f) {
        warnings << "Burnt sugar + low cream: not enough cream to temper the bitter burnt flavor.";
    } else if (heat > 350.0f && butterRaw > 0.1f && butter < 10.0f) {
        warnings << "Burnt sugar + low butter: nothing rich enough to balance the bitterness.";
    } else if (heat > 350.0f) {
        warnings << "Heat too high: sugar is burning. Bitter flavor will dominate even with good cream and butter.";
    } else if (heat < 320.0f) {
        warnings << "Heat too low: sugar won't melt at this temperature. Caramelization requires at least 320°F.";
    }

    // Cream + Butter
    if (creamRaw <= 0.1f || butterRaw <= 0.1f) {
        // - some code -
    } else if (cream < 30.0f && butter < 10.0f) {
        warnings << "Low cream + low butter: caramel will be extremely thick and grainy, more like hard toffee.";
    } else if (cream > 200.0f && butter > 130.0f) {
        warnings << "High cream + high butter: caramel will be very thin and oily, ratios are competing.";
    } else if (cream > 200.0f && butter < 10.0f) {
        warnings << "High cream + low butter: thin and watery, lacks the richness butter provides.";
    } else if (cream < 30.0f && butter > 100.0f) {
        warnings << "Low cream + high butter: very rich and thick, may separate on cooling.";
    }

    // Sugar amount
    if (sugarRaw > 0.1f && creamRaw > 0.1f && results.value("Sugar").level == Level::CriticalHigh) {
        warnings << "Critical sugar amount: cream expansion in the pot will be intense. Use a large pot!";
    }

    return warnings;
}

// Determines final outcome of caramel
QString CaramelRecipe::decideOutcome(const QMap<QString, IngredientResult>& results,
                                     const QStringList& warnings) const {
    for (auto it = results.begin(); it != results.end(); ++it) {
        if (it.value().isCritical()) {
            return "Critical failure — your caramel couldn't come together.";
        }
    }

    if (!warnings.isEmpty()) {
        return "Your caramel will have some consistency or flavor issues.";
    }

    if (results.value("Cream").level == Level::Low) {
        return "Thick, rich caramel — great for dipping or candy making.";
    } else if (results.value("Cream").level == Level::High) {
        return "Thin pourable caramel — great as a sauce or drizzle.";
    }

    return "Perfect caramel — rich flavor and great consistency!";
}
