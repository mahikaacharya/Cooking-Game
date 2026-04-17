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
                                               const QMap<QString, IngredientResult>& results) const {
    QStringList warnings;

    float sugar = inputs.value("Sugar", 0.0f);
    if (sugar <= 0.0f) return {"No sugar provided: caramelization impossible."};

    float cream  = inputs.value("Cream", 0.0f);
    float butter = inputs.value("Butter", 0.0f);
    float heat   = inputs.value("Heat", 0.0f);

    if (cream > 75.0f && butter < 6.0f)
        warnings << "High cream + low butter: too watery, won't have enough richness.";
    if (cream < 50.0f && butter > 37.0f)
        warnings << "Low cream + high butter: very rich but may be too thick and heavy.";
    if (heat > 350.0f && cream < 50.0f)
        warnings << "Burnt sugar + low cream: nothing to rescue the bitter flavor.";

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
