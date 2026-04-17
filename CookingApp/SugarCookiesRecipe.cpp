#include "SugarCookiesRecipe.h"

QString scienceCookie = "A sugar cookie, or sugar biscuit, is a cookie with the main"
                        " ingredients being sugar, flour, butter, eggs, vanilla, and"
                        " either baking powder or baking soda. Sugar cookies may"
                        " be formed by hand, dropped, or rolled and cut into shapes."
                        " They may be decorated with additional sugar, icing, sprinkles,"
                        " or a combination of these. Decorative shapes and figures can be"
                        " cut into the rolled-out dough using a cookie cutter.\n\nFrom Wikipedia.";

SugarCookiesRecipe::SugarCookiesRecipe() : Recipe("Sugar Cookies", scienceCookie) {

    addIngredient(Ingredient("Flour", "g", "650",
                             {100.0f, 100.0f, 1200.0f, 1200.0f},
                             {
                                 {Level::CriticalLow,  "Under 100g: too small to realistically measure other ingredients. Critical failure."},
                                 {Level::Low,          "Small amount: everything else scales from flour, small yield."},
                                 {Level::Good,         "Good base amount: everything else scales from here."},
                                 {Level::High,         "Large batch: more than a small bakery uses in a day."},
                                 {Level::CriticalHigh, "Over 1200g: more than a small bakery uses in a day. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Sugar", "%", "293",
                             {30.0f, 40.0f, 50.0f, 60.0f},
                             {
                                 {Level::CriticalLow,  "0-30%: pointless amount of sugar, no sweetness or structure."},
                                 {Level::Low,          "30-40%: not very sweet, likely to spread too much."},
                                 {Level::Good,         "40-50%: good sweetness and structure."},
                                 {Level::High,         "50-60%: softer, spread-resistant cookies."},
                                 {Level::CriticalHigh, "60%+: grainy and borderline inedible. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Butter", "%", "423",
                             {36.0f, 60.0f, 70.0f, 80.0f},
                             {
                                 {Level::CriticalLow,  "0-36%: just powders mixed together, no fat to bind."},
                                 {Level::Low,          "36-60%: very dry and crumbly, gets hard fast."},
                                 {Level::Good,         "60-70%: good fat content, great texture."},
                                 {Level::High,         "70-80%: very spready and oily, dough is thin."},
                                 {Level::CriticalHigh, "80%+: just butter with some powders. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Eggs", "%", "81",
                             {10.0f, 10.0f, 15.0f, 30.0f},
                             {
                                 {Level::CriticalLow,  "0-10%: very dense and crumbly, no structure."},
                                 {Level::Low,          "0-10%: dense, crumbly cookie, less spread."},
                                 {Level::Good,         "10-15%: strong cookie structure."},
                                 {Level::High,         "15-30%: spongy, cakey cookie."},
                                 {Level::CriticalHigh, "30%+: too soupy, turns to scrambled eggs when baked. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Vanilla Extract", "%", "23",
                             {0.0f, 2.0f, 5.0f, 5.0f},
                             {
                                 {Level::CriticalLow,  "No vanilla: bland cookies."},
                                 {Level::Low,          "0-2%: bland cookies, lacking flavor depth."},
                                 {Level::Good,         "2-5%: good flavor balance."},
                                 {Level::High,         "2-5%: still good flavor."},
                                 {Level::CriticalHigh, "5%+: bitter, soapy, alcoholic taste. Critical failure."}
                             }
                             ));

    addIngredient(Ingredient("Salt", "%", "10",
                             {0.0f, 1.0f, 2.0f, 5.0f},
                             {
                                 {Level::CriticalLow,  "No salt: too sweet, lacking balance."},
                                 {Level::Low,          "0-1%: slightly less flavorful but not bad."},
                                 {Level::Good,         "1-2%: good balance, enhances sweetness."},
                                 {Level::High,         "2-5%: metallic taste, unpleasant."},
                                 {Level::CriticalHigh, "5%+: inedible. Critical failure."}
                             }
                             ));
}

QStringList SugarCookiesRecipe::examineInteractions(const QMap<QString, float>& inputs,
                                                    const QMap<QString, IngredientResult>& results) const {
    QStringList warnings;

    float base = inputs.value("Flour", 0.0f);
    if (base <= 0) return {"Missing base: Flour."};

    float butter = inputs.value("Butter", 0.0f);
    float eggs   = inputs.value("Eggs", 0.0f);
    float sugar  = inputs.value("Sugar", 0.0f);

    if (butter < 60.0f && eggs < 10.0f)
        warnings << "Low butter + low eggs: very crumbly and dry, lacks fat and structure.";
    if (butter < 60.0f && eggs > 15.0f)
        warnings << "Low butter + high eggs: eggs have nothing to bind to, spreads too easily.";
    if (butter > 70.0f && eggs < 10.0f)
        warnings << "High butter + low eggs: butter can't bind well, crumbly but spreads too much.";
    if (butter > 70.0f && eggs > 15.0f)
        warnings << "High butter + high eggs: spreads too easily unless sugar is increased.";
    if (sugar < 40.0f && butter < 60.0f)
        warnings << "Low sugar + low butter: very little dough, super floury taste.";
    if (sugar < 40.0f && butter > 70.0f)
        warnings << "Low sugar + high butter: spreads too easily, crispy not soft.";
    if (sugar > 50.0f && butter < 60.0f)
        warnings << "High sugar + low butter: crumbly, can't hold together.";
    if (sugar > 50.0f && butter > 70.0f)
        warnings << "High sugar + high butter: bland unless other ingredients are scaled up.";

    return warnings;
}

QString SugarCookiesRecipe::decideOutcome(const QMap<QString, IngredientResult>& results,
                                          const QStringList& warnings) const {
    for (auto it = results.begin(); it != results.end(); ++it)
        if (it.value().isCritical())
            return "Critical failure — your cookies couldn't come together properly.";

    if (!warnings.isEmpty())
        return "Your cookies will have some texture or structural issues.";

    if (results.value("Butter").level == Level::High)
        return "Thin and spready cookies — try chilling the dough before baking.";
    if (results.value("Eggs").level == Level::High)
        return "Cakey cookies — more like a soft cake than a crisp cookie.";

    return "Great ratios — you should get a well-structured, flavorful sugar cookie!";
}
