#include "SugarCookiesRecipe.h"

QString scienceCookie = "A sugar cookie, or sugar biscuit, is a cookie with the main"
                        " ingredients being sugar, flour, butter, eggs, vanilla, and"
                        " either baking powder or baking soda. Sugar cookies may"
                        " be formed by hand, dropped, or rolled and cut into shapes."
                        " They may be decorated with additional sugar, icing, sprinkles,"
                        " or a combination of these. Decorative shapes and figures can be"
                        " cut into the rolled-out dough using a cookie cutter.\n\nFrom Wikipedia.";

SugarCookiesRecipe::SugarCookiesRecipe() : Recipe("Sugar Cookies", scienceCookie) {

    m_baseIngredient = "Flour";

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
                                                    const QMap<QString, float>& ratios,
                                                    const QMap<QString, IngredientResult>& results) const {
    QStringList warnings;

    float flourRaw   = inputs.value("Flour",           0.0f);
    float butterRaw  = inputs.value("Butter",          0.0f);
    float sugarRaw   = inputs.value("Sugar",           0.0f);
    float eggsRaw    = inputs.value("Eggs",            0.0f);
    float vanillaRaw = inputs.value("Vanilla Extract", 0.0f);
    float saltRaw    = inputs.value("Salt",            0.0f);

    float butter  = ratios.value("Butter",          0.0f);
    float sugar   = ratios.value("Sugar",           0.0f);
    float eggs    = ratios.value("Eggs",            0.0f);
    float vanilla = ratios.value("Vanilla Extract", 0.0f);
    float salt    = ratios.value("Salt",            0.0f);
    int presentCount = 0;

    if (flourRaw   > 0.1f) presentCount++;
    if (butterRaw  > 0.1f) presentCount++;
    if (sugarRaw   > 0.1f) presentCount++;
    if (eggsRaw    > 0.1f) presentCount++;
    if (vanillaRaw > 0.1f) presentCount++;
    if (saltRaw    > 0.1f) presentCount++;

    if (presentCount == 0) {
        warnings << "The bowl is empty! Cookies require flour, fat, and sugar to form a dough.";
        return warnings;
    }

    if (presentCount == 1) {
        if (flourRaw > 0.1f) {
            warnings << "You have flour for structure, but no fat to tenderize it. You need butter!";
        } else if (vanillaRaw > 0.1f) {
            warnings << "Vanilla extract is a powerful aromatic, but it needs a dough base to carry the flavor.";
        } else if (saltRaw > 0.1f) {
            warnings << "Salt enhances flavor, but salt alone isn't a cookie! Add your flour and butter.";
        } else if (butterRaw > 0.1f) {
            warnings << "You've added butter, but without flour it will just melt. Add dry ingredients!";
        } else if (sugarRaw > 0.1f) {
            warnings << "Sugar provides sweetness and browning, but needs a dough structure to hold it.";
        } else if (eggsRaw > 0.1f) {
            warnings << "Eggs are a binder with nothing to bind! Add flour and fat.";
        }
        return warnings;
    }

    // 4. MISSING ANCHOR CHECK
    if (flourRaw <= 0.1f) {
        warnings << "Missing Flour: As the structural anchor, cookie ratios cannot be calculated without the flour base.";
        return warnings;
    }

    // 5. FLAVOR SCIENCE (Vanilla & Salt Interactions)
    if (vanillaRaw <= 0.1f) {
        warnings << "Missing Aromatic: Without vanilla, the cookies will lack flavor depth and taste 'flat.'";
    }
    if (saltRaw <= 0.1f) {
        warnings << "Missing Electrolyte: Salt is required to balance the sweetness. Without it, the sugar will be cloying.";
    }

    // High Salt + Low Sugar interaction
    if (salt > 2.0f && sugar < 40.0f) {
        warnings << "Flavor Imbalance: High salt combined with low sugar will make these cookies taste savory/bread-like.";
    }

    // 6. STRUCTURAL INTERACTIONS
    if (butterRaw <= 0.1f)
        warnings << "No Fat: Without butter, there is no fat to coat the flour. The result will be rock-hard and dry.";

    if (eggsRaw <= 0.1f)
        warnings << "No Binder: Without eggs, the dough has no structural 'glue' and will crumble into sand.";

    if (butter > 70.0f && sugar < 40.0f)
        warnings << "Greasy Spread: High fat and low sugar creates a cookie that melts into an oily puddle.";
    else if (sugar > 50.0f && butter < 60.0f)
        warnings << "Sugar Crystallization: High sugar and low fat will lead to an extremely brittle, hard cookie.";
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
