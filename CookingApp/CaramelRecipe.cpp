#include "CaramelRecipe.h"

QString scienceCaramel = "Caramel is a range of food ingredients made by heating sugars "
                  "to high temperatures. It is used as a flavoring in puddings and"
                  " desserts, as a filling in bonbons or candy bars, as a topping "
                  "for ice cream and custard, and as a colorant commonly used in drinks."
                  "\n\nThe process of caramelization primarily consists of heating sugars "
                  "slowly to around 170 °C (340 °F). As the sugar heats, the molecules "
                  "break down and re-form into compounds with a characteristic colour "
                  "and flavour.\n\nFrom Wikipedia.";

CaramelRecipe::CaramelRecipe() : Recipe("Caramel", scienceCaramel) {

    m_baseIngredient = "Sugar";

    addIngredient(Ingredient("Sugar", "g", "450",
                             {100.0f, 100.0f, 800.0f, 800.0f},
                             {
                                 {Level::CriticalLow,  "Too little sugar: nothing to caramelize."},
                                 {Level::Low,          "Low sugar: small yield, weak caramel flavor."},
                                 {Level::Good,         "Good amount: enough sugar to develop rich caramel."},
                                 {Level::High,         "High sugar: large batch, watch your pot size."},
                                 {Level::CriticalHigh, "Over 800g: exceeds most large pots, cream expansion risk. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Cream", "%", "281",
                             {15.0f, 50.0f, 75.0f, 100.0f},
                             {
                                 {Level::CriticalLow,  "0-15%: very hard candy, not sauce-like at all."},
                                 {Level::Low,          "15-50%: very thick, can be too rich."},
                                 {Level::Good,         "50-75%: nice thick sauce, great texture."},
                                 {Level::High,         "75-100%: thin caramel sauce, still tasty."},
                                 {Level::CriticalHigh, "100%+: too thin, ruins the flavor. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Butter", "%", "97",
                             {6.0f, 6.0f, 37.0f, 50.0f},
                             {
                                 {Level::CriticalLow,  "0-6%: too brittle, not rich enough."},
                                 {Level::Low,          "0-6%: thin, not rich flavor, more brittle."},
                                 {Level::Good,         "37-50%: rich, well-rounded caramel sauce."},
                                 {Level::High,         "37-50%: still good."},
                                 {Level::CriticalHigh, "50%+: too oily, will separate. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Heat", "°F", "345",
                             {320.0f, 340.0f, 350.0f, 350.0f},
                             {
                                 {Level::CriticalLow,  "Below 320°F: sugar stays a powder, won't caramelize."},
                                 {Level::Low,          "320-340°F: thin, watery, weak flavor."},
                                 {Level::Good,         "340-350°F: perfect color and flavor development."},
                                 {Level::High,         "340-350°F: right at the edge, watch carefully."},
                                 {Level::CriticalHigh, "350°F+: burnt sugar, bitter flavor. Critical failure."}
                             }
                             ));
}

QStringList CaramelRecipe::examineInteractions(const QMap<QString, float>& inputs,
                                               const QMap<QString, float>& ratios,
                                               const QMap<QString, IngredientResult>& results) const {
    QStringList warnings;

    // Raw counts — presence checks only
    float sugarRaw  = inputs.value("Sugar",  0.0f);
    float creamRaw  = inputs.value("Cream",  0.0f);
    float butterRaw = inputs.value("Butter", 0.0f);
    float heatRaw   = inputs.value("Heat",   0.0f);

    // Ratios — threshold comparisons
    float cream  = ratios.value("Cream",  0.0f);
    float butter = ratios.value("Butter", 0.0f);
    float heat   = ratios.value("Heat",   0.0f);

    // ── Solo check ───────────────────────────────────────────────────────
    int presentCount = 0;
    if (sugarRaw  > 0) presentCount++;
    if (creamRaw  > 0) presentCount++;
    if (butterRaw > 0) presentCount++;
    if (heatRaw   > 0) presentCount++;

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

    // ── Missing ingredient warnings ───────────────────────────────────────
    if (sugarRaw > 0.1f && heatRaw <= 70.0f) {
        if (creamRaw > 0.1f) {
            warnings << "Sugar and cream are sitting in the pot, but without Heat, no caramelization can occur. "
                        "Thermal decomposition requires at least 320°F.";
        } else {
            warnings << "No heat: sugar won't caramelize without energy. You just have sugar sitting in a pot.";
        }
    }
    else if (heatRaw > 70.0f && sugarRaw <= 0.1f) {
        warnings << "No sugar: there's nothing to caramelize. You are simply heating the air or other ingredients.";
    }

    if (sugarRaw > 0.1f && heatRaw > 320.0f && creamRaw <= 0.1f)
        warnings << "No cream: caramelized sugar without liquid dairy will set into hard candy (barley sugar) rather than a sauce.";

    if (sugarRaw > 0.1f && heatRaw > 320.0f && butterRaw <= 0.1f)
        warnings << "No butter: the caramel will lack the emulsified fats needed for a rich, rounded flavor profile.";

    // ── Heat interactions ─────────────────────────────────────────────────

    if (heatRaw <= 70.0f) {
        // already caught above
    } else if (heat > 350.0f) {
        if (cream < 50.0f || butter < 37.0f) {
            warnings << "Critical Burn: Heat is above 350°F and you lack enough fat/dairy to stop the "
                        "cooking process. Carbonization is likely.";
        } else {
            warnings << "Heat too high: Sugar is carbonizing. Even with good cream, a bitter flavor will dominate.";
        }
    } else if (heat < 320.0f && sugarRaw > 0.1f) {
        warnings << "Heat too low: The sugar is melting but not yet 'breaking.' Caramelization (thermal decomposition) "
                    "requires the temperature to hit at least 320°F.";
    }
    // ── Cream + Butter ────────────────────────────────────────────────────

    if (creamRaw <= 0.1f || butterRaw <= 0.1f) {
        // already caught above
    } else if (cream < 50.0f && butter < 37.0f)
        warnings << "Low cream + low butter: This will produce a very stiff, tooth-cracking toffee texture.";
    else if (cream > 75.0f && butter > 37.0f)
        warnings << "High cream + high butter: The caramel may separate; too much fat and liquid for the sugar to suspend.";
    else if (cream > 75.0f && butter < 37.0f)
        warnings << "High cream + low butter: The sauce will be thin and watery, lacking the body provided by butter fats.";

    // ── Sugar amount ──────────────────────────────────────────────────────
    if (sugarRaw > 0.1f && creamRaw > 0.1f && results.value("Sugar").level == Level::CriticalHigh)
        warnings << "Large Batch Warning: Adding cream to this much hot sugar causes massive steam expansion. Be careful!";

    return warnings;
}

QString CaramelRecipe::decideOutcome(const QMap<QString, IngredientResult>& results,
                                     const QStringList& warnings) const {
    for (auto it = results.begin(); it != results.end(); ++it)
        if (it.value().isCritical())
            return "Critical failure — your caramel couldn't come together.";

    if (!warnings.isEmpty())
        return "Your caramel will have some consistency or flavor issues.";

    if (results.value("Cream").level == Level::Low)
        return "Thick, rich caramel — great for dipping or candy making.";
    if (results.value("Cream").level == Level::High)
        return "Thin pourable caramel — great as a sauce or drizzle.";

    return "Perfect caramel — rich flavor and great consistency!";
}
