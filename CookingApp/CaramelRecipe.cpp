/**
 * @file CaramelRecipe.cpp
 * @brief Simulates the process of caramelization, seing how sugar reacts
 * to high heat and how the addition of fats and dairy creates a stable sauce or candy.
 * AI was used in this section.
 *
 * @author Mahika Acharya
 * @version 04.19.2026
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
                             {50.0f, 100.0f, 500.0f, 700.0f},
                             {
                                 {Level::CriticalLow,  "Under 50g: too little sugar to caramelize meaningfully. The thin layer of molten sugar burns almost immediately on contact with heat."},
                                 {Level::Low,          "50-100g: small batch. Caramelization is possible but the pot must be watched very carefully as the margin for error is small."},
                                 {Level::Good,         "100-500g: ideal range for home caramel. Enough sugar to caramelize evenly without overwhelming the pot."},
                                 {Level::High,         "500-700g: large batch. The cream expansion when added will be very vigorous — use a tall pot and add cream very slowly."},
                                 {Level::CriticalHigh, "Over 700g: exceeds safe home pot capacity. Cream expansion risk is extreme and caramelization becomes uneven. Critical failure."}
                             }));

    addIngredient(Ingredient("Cream", "g", "120",
                             {20.0f, 60.0f, 180.0f, 240.0f},
                             {
                                 {Level::CriticalLow,  "Under 20g: almost no cream means the caramelized sugar cools into a hard brittle candy rather than a pourable sauce."},
                                 {Level::Low,          "20-60g: too little cream to fully dissolve the caramelized sugar solids. The result is a very thick, almost toffee-like consistency."},
                                 {Level::Good,         "60-180g: ideal cream range. The fat and water in cream dissolve the caramel compounds and create a smooth, pourable sauce."},
                                 {Level::High,         "180-240g: excess cream dilutes the caramel concentration. The sauce is thinner and the roasted sugar flavor is less pronounced."},
                                 {Level::CriticalHigh, "Over 240g: too much cream overwhelms the caramel. Flavor is very weak and the sauce won't thicken even when cooled. Critical failure."}
                             }));

    addIngredient(Ingredient("Butter", "g", "80",
                             {10.0f, 40.0f, 120.0f, 160.0f},
                             {
                                 {Level::CriticalLow,  "Under 10g: virtually no butter. The caramel lacks the fat emulsification that gives it its glossy, smooth, rich mouthfeel."},
                                 {Level::Low,          "10-40g: not enough butter to fully emulsify with the sugar and cream. The sauce may feel grainy or slightly broken."},
                                 {Level::Good,         "40-120g: ideal butter range. Fat molecules emulsify with the sugar solution creating a stable, glossy, rich caramel sauce."},
                                 {Level::High,         "120-160g: excess butter cannot be fully absorbed into the caramel emulsion. The sauce may feel greasy or separate on cooling."},
                                 {Level::CriticalHigh, "Over 160g: the butter-to-caramel ratio is too high. The emulsion breaks and the sauce separates into an oily layer on top. Critical failure."}
                             }));

    addIngredient(Ingredient("Heat", "°F", "345",
                             {310.0f, 325.0f, 355.0f, 365.0f},
                             {
                                 {Level::CriticalLow,  "Below 310°F: sugar molecules don't have enough kinetic energy to break their bonds. The sugar stays crystalline and powdery — no caramelization occurs."},
                                 {Level::Low,          "310-325°F: sugar begins to melt but caramelization reactions are incomplete. The result is a pale, weakly flavored syrup with no depth."},
                                 {Level::Good,         "325-355°F: ideal caramelization zone. Sugar molecules break down and re-form into hundreds of new compounds giving caramel its characteristic color and complex flavor."},
                                 {Level::High,         "355-365°F: approaching the burn threshold. Bitter compounds are starting to form — remove from heat immediately and add cream now."},
                                 {Level::CriticalHigh, "Over 365°F: sugar has burned. Acrid, bitter pyrolysis products dominate. The caramel is ruined and cannot be saved. Critical failure."}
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
// Determines final outcome of caramel
QString CaramelRecipe::decideOutcome(const QMap<QString, IngredientResult>& results,
                                     const QStringList& warnings) const
{
    for (auto it = results.begin(); it != results.end(); ++it) {
        if (it.value().isCritical()) {
            return "Critical failure — your caramel couldn't come together.";
        }
    }

    QStringList goodThings;
    QStringList badThings;

    if (results.value("Sugar").level == Level::Good) {
        goodThings << "sugar amount";
    }
    if (results.value("Cream").level == Level::Good) {
        goodThings << "cream ratio";
    }
    if (results.value("Butter").level == Level::Good) {
        goodThings << "butter richness";
    }
    if (results.value("Heat").level == Level::Good) {
        goodThings << "heat level";
    }

    if (results.value("Heat").level == Level::High) {
        badThings << "heat is too high — sugar is at risk of burning";
    }
    if (results.value("Heat").level == Level::Low) {
        badThings << "heat is too low — sugar won't caramelize properly";
    }
    if (results.value("Cream").level == Level::High) {
        badThings << "cream is high — caramel will be thin and watery";
    }
    if (results.value("Cream").level == Level::Low) {
        badThings << "cream is low — caramel will be very thick and brittle";
    }
    if (results.value("Butter").level == Level::High) {
        badThings << "butter is high — caramel may separate and feel oily";
    }
    if (results.value("Butter").level == Level::Low) {
        badThings << "butter is low — caramel will lack richness and depth";
    }

    if (!warnings.isEmpty() && goodThings.isEmpty()) {
        return "Needs work — check the science notes for what to fix.";
    }

    if (results.value("Cream").level == Level::Low && goodThings.size() >= 2) {
        return "Thick caramel candy — great for dipping or wrapping, not a pourable sauce.";
    }
    if (results.value("Cream").level == Level::High && goodThings.size() >= 2) {
        return "Thin pourable caramel — great as a sauce or drizzle.";
    }

    if (goodThings.size() >= 3 && badThings.isEmpty()) {
        return "Perfect caramel — rich flavor, great color, and ideal consistency!";
    }

    if (!goodThings.isEmpty() && !badThings.isEmpty()) {
        return "Good caramel — your " + goodThings.join(", ") +
               " are right, but " + badThings.join(" and ") + ".";
    }

    if (!goodThings.isEmpty()) {
        return "Good effort! Your " + goodThings.join(", ") + " are well measured.";
    }

    return "Caramel needs adjustment — check the breakdown above.";
}
