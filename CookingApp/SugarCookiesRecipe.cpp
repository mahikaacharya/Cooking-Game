/**
 * @file SugarCookiesRecipe.cpp
 * @brief Simulates the scientific balance between fats, binders,
 * and starches to create the ideal sugar cookie texture.
 *
 * @author Mahika Acharya
 * @version 04/19/2026
 */

#include "SugarCookiesRecipe.h"

QString scienceCookie = "A sugar cookie, or sugar biscuit, is a cookie with the main"
                        " ingredients being sugar, flour, butter, eggs, vanilla, and"
                        " either baking powder or baking soda. Sugar cookies may"
                        " be formed by hand, dropped, or rolled and cut into shapes."
                        " They may be decorated with additional sugar, icing, sprinkles,"
                        " or a combination of these. Decorative shapes and figures can be"
                        " cut into the rolled-out dough using a cookie cutter.\n\nFrom Wikipedia.";

// Constructs SugarcookiesRecipe
SugarCookiesRecipe::SugarCookiesRecipe() : Recipe("Sugar Cookies", scienceCookie)
{

    addIngredient(Ingredient("Flour", "g", "300",
                             {100.0f, 100.0f, 1200.0f, 1200.0f},
                             {
                                 {Level::CriticalLow,  "Under 100g: too small to realistically measure other ingredients."},
                                 {Level::Low,          "Small batch — ratios still matter, just a smaller yield."},
                                 {Level::Good,         "100-1200g: solid batch size, good for gluten development."},
                                 {Level::High,         "Large batch — make sure your bowl is big enough!"},
                                 {Level::CriticalHigh, "Over 1200g: exceeds home kitchen capacity. Critical failure."}
                             }));

    addIngredient(Ingredient("Sugar", "g", "200",
                             {0.1f, 100.0f, 220.0f, 270.0f},
                             {
                                 {Level::CriticalLow,  "No sugar: no sweetness, no browning, no spread. Not a cookie."},
                                 {Level::Low,          "Under 100g: not very sweet, cookies will spread too much and be pale."},
                                 {Level::Good,         "100-220g: good sweetness, proper spread, nice golden brown."},
                                 {Level::High,         "220-270g: very sweet and soft, spread-resistant but dense."},
                                 {Level::CriticalHigh, "Over 270g: grainy texture, sugar crystals won't dissolve. Critical failure."}
                             }));

    addIngredient(Ingredient("Butter", "g", "170",
                             {0.1f, 80.0f, 185.0f, 220.0f},
                             {
                                 {Level::CriticalLow,  "No butter: no fat to tenderize the gluten. Result is rock-hard and dry."},
                                 {Level::Low,          "Under 80g: too little fat, cookies will be dry, crumbly and tough."},
                                 {Level::Good,         "80-185g: great fat content, tender crumb with good structure."},
                                 {Level::High,         "185-220g: cookies will spread a lot and be thin and greasy."},
                                 {Level::CriticalHigh, "Over 220g: way too much fat, dough won't hold shape. Critical failure."}
                             }));

    addIngredient(Ingredient("Eggs", "g", "50",
                             {0.1f, 25.0f, 65.0f, 90.0f},
                             {
                                 {Level::CriticalLow,  "No eggs: no binding agent, cookies crumble into sand after baking."},
                                 {Level::Low,          "Under 25g: not enough binding, cookies are fragile and fall apart."},
                                 {Level::Good,         "25-65g: great structure, cookies hold together with a nice chew."},
                                 {Level::High,         "65-90g: too much egg protein, cookies become spongy and cakey."},
                                 {Level::CriticalHigh, "Over 90g: dough is too wet and eggy, bakes into scrambled egg texture. Critical failure."}
                             }));

    addIngredient(Ingredient("Vanilla Extract", "g", "5",
                             {0.1f, 2.0f, 8.0f, 12.0f},
                             {
                                 {Level::CriticalLow,  "No vanilla: cookies will taste flat and one-dimensional."},
                                 {Level::Low,          "Under 2g: barely detectable vanilla, noticeable flavor gap."},
                                 {Level::Good,         "2-8g: warm, aromatic vanilla flavor that rounds out the sweetness."},
                                 {Level::High,         "8-12g: strong vanilla, still pleasant but slightly medicinal."},
                                 {Level::CriticalHigh, "Over 12g: bitter, soapy, alcoholic aftertaste. Critical failure."}
                             }));

    addIngredient(Ingredient("Salt", "g", "4",
                             {0.1f, 2.0f, 6.0f, 10.0f},
                             {
                                 {Level::CriticalLow,  "No salt: cookies taste cloyingly sweet with no complexity."},
                                 {Level::Low,          "Under 2g: slightly flat flavor, sweetness isn't balanced."},
                                 {Level::Good,         "2-6g: salt enhances sweetness and adds flavor depth. Perfect."},
                                 {Level::High,         "6-10g: noticeably salty, overpowers the sweetness."},
                                 {Level::CriticalHigh, "Over 10g: inedible saltiness. Critical failure."}
                             }));
}

// Analyzes interactions like tenderizing effect of fat vs protein binding
QStringList SugarCookiesRecipe::examineInteractions(const QMap<QString, float>& inputs,
                                                    const QMap<QString, float>& ratios,
                                                    const QMap<QString, IngredientResult>& results) const
{

    QStringList warnings;

    float flourRaw   = inputs.value("Flour",           0.0f);
    float sugarRaw   = inputs.value("Sugar",           0.0f);
    float butterRaw  = inputs.value("Butter",          0.0f);
    float eggsRaw    = inputs.value("Eggs",            0.0f);
    float vanillaRaw = inputs.value("Vanilla Extract", 0.0f);
    float saltRaw    = inputs.value("Salt",            0.0f);

    float flour   = ratios.value("Flour",           0.0f);
    float sugar   = ratios.value("Sugar",           0.0f);
    float butter  = ratios.value("Butter",          0.0f);
    float eggs    = ratios.value("Eggs",            0.0f);
    float salt    = ratios.value("Salt",            0.0f);

    int presentCount = 0;
    if (flourRaw   > 0.1f) {
        presentCount++;
    }
    if (butterRaw  > 0.1f) {
        presentCount++;
    }
    if (sugarRaw   > 0.1f) {
        presentCount++;
    }
    if (eggsRaw    > 0.1f) {
        presentCount++;
    }
    if (vanillaRaw > 0.1f) {
        presentCount++;
    }
    if (saltRaw    > 0.1f) {
        presentCount++;
    }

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

    // Missing ingredient warnings
    if (flourRaw <= 0.1f) {
        warnings << "No flour: flour is the structural anchor of a cookie. Without gluten there is no dough.";
        return warnings;
    }
    if (butterRaw <= 0.1f) {
        warnings << "No butter: fat coats gluten strands and keeps cookies tender. Without it the result is rock-hard.";
    }
    if (eggsRaw <= 0.1f) {
        warnings << "No eggs: eggs provide the binding proteins that hold the dough together. Cookies will crumble.";
    }
    if (sugarRaw <= 0.1f) {
        warnings << "No sugar: sugar does more than sweeten — it controls spread and gives cookies their golden color.";
    }
    if (vanillaRaw <= 0.1f) {
        warnings << "No vanilla: the cookies will taste flat and one-dimensional without this key aromatic.";
    }
    if (saltRaw <= 0.1f) {
        warnings << "No salt: salt balances sweetness and enhances all other flavors. These will taste cloying.";
    }

    // Butter + Eggs (gram thresholds)
    if (butterRaw > 0.1f && eggsRaw > 0.1f) {
        if (butter > 185.0f && eggs > 65.0f) {
            warnings << "High butter + high eggs: too much fat and liquid together. Dough spreads into a flat greasy puddle.";
        } else if (butter > 185.0f && eggs < 25.0f) {
            warnings << "High butter + low eggs: butter can't bind without enough eggs. Cookies spread and fall apart.";
        } else if (butter < 80.0f && eggs > 65.0f) {
            warnings << "Low butter + high eggs: protein-heavy dough with not enough fat. Cookies will be rubbery and tough.";
        } else if (butter < 80.0f && eggs < 25.0f) {
            warnings << "Low butter + low eggs: very dry, crumbly dough. Lacks both fat and binding structure.";
        }
    }

    // Sugar + Butter
    if (sugarRaw > 0.1f && butterRaw > 0.1f) {
        if (sugar > 220.0f && butter > 185.0f) {
            warnings << "High sugar + high butter: cookies will be very greasy and sweet, spreading into thin crispy discs.";
        } else if (sugar > 220.0f && butter < 80.0f) {
            warnings << "High sugar + low butter: not enough fat to dissolve the sugar. Cookies will be gritty and crumbly.";
        } else if (sugar < 100.0f && butter > 185.0f) {
            warnings << "Low sugar + high butter: too much fat with not enough sugar for structure. Cookies melt flat.";
        } else if (sugar < 100.0f && butter < 80.0f) {
            warnings << "Low sugar + low butter: very dry, bland dough with almost no flavor or tenderness.";
        }
    }

    // Sugar + Eggs
    if (sugarRaw > 0.1f && eggsRaw > 0.1f) {
        if (sugar > 220.0f && eggs > 65.0f) {
            warnings << "High sugar + high eggs: cookies will be dense, cakey, and very sweet.";
        } else if (sugar < 100.0f && eggs < 25.0f) {
            warnings << "Low sugar + low eggs: pale, fragile cookies with no structure or flavor.";
        }
    }

    // Flour interactions
    if (flourRaw > 0.1f) {
        if (flour > 1200.0f && butter < 80.0f && eggs < 25.0f) {
            warnings << "Way too much flour + low butter + low eggs: extremely dry and unworkable dough.";
        } else if (flour > 1200.0f && butter < 80.0f) {
            warnings << "Too much flour + low butter: fat can't coat all the flour particles. Very dry dough.";
        }
    }

    // Salt + Sugar
    if (saltRaw > 0.1f && sugarRaw > 0.1f && salt > 6.0f && sugar < 100.0f) {
        warnings << "High salt + low sugar: salt overwhelms the weak sweetness. Cookies will taste savory and off.";
    }

    // Three-way
    if (butter > 185.0f && eggs > 65.0f && sugar < 100.0f) {
        warnings << "High butter + high eggs + low sugar: nothing to hold the fat and liquid together. Total structural failure.";
    } else if (butter < 80.0f && eggs < 25.0f && sugar < 100.0f) {
        warnings << "Low butter + low eggs + low sugar: all three key components are too low. This won't form a dough.";
    }

    return warnings;
}

QString SugarCookiesRecipe::decideOutcome(const QMap<QString, IngredientResult>& results,
                                          const QStringList& warnings) const
{
    for (auto it = results.begin(); it != results.end(); ++it) {
        if (it.value().isCritical()) {
            return "Critical failure — your cookies couldn't come together properly.";
        }
    }

    QStringList goodThings;
    QStringList badThings;

    if (results.value("Flour").level  == Level::Good) {
        goodThings << "flour amount";
    }
    if (results.value("Butter").level == Level::Good) {
        goodThings << "butter ratio";
    }
    if (results.value("Sugar").level  == Level::Good) {
        goodThings << "sugar level";
    }
    if (results.value("Eggs").level   == Level::Good) {
        goodThings << "egg quantity";
    }
    if (results.value("Salt").level   == Level::Good) {
        goodThings << "salt balance";
    }
    if (results.value("Vanilla Extract").level == Level::Good) {
        goodThings << "vanilla flavor";
    }

    if (results.value("Butter").level == Level::High) {
        badThings << "butter is a little high — cookies may spread";
    }
    if (results.value("Butter").level == Level::Low) {
        badThings << "butter is a little low — cookies may be dry";
    }
    if (results.value("Sugar").level  == Level::High) {
        badThings << "sugar is a little high — cookies will be very sweet";
    }
    if (results.value("Sugar").level  == Level::Low) {
        badThings << "sugar is a little low — cookies may be pale and bland";
    }
    if (results.value("Eggs").level   == Level::High) {
        badThings << "eggs are a little high — expect a cakey texture";
    }
    if (results.value("Eggs").level   == Level::Low) {
        badThings << "eggs are a little low — cookies may crumble";
    }
    if (results.value("Salt").level   == Level::Low) {
        badThings << "could use a touch more salt for flavor depth";
    }
    if (results.value("Vanilla Extract").level == Level::Low) {
        badThings << "vanilla is on the light side";
    }

    if (!warnings.isEmpty() && goodThings.isEmpty()) {
        return "Needs work — check the science notes for what to fix.";
    }

    if (goodThings.size() >= 4 && badThings.isEmpty()) {
        return "Great ratios — you should get a well-structured, flavorful sugar cookie!";
    }

    if (!goodThings.isEmpty() && !badThings.isEmpty()) {
        return "Solid cookie — your " + goodThings.join(", ") +
               " are spot on, but " + badThings.join(" and ") + ".";
    }

    if (!goodThings.isEmpty()) {
        return "Good effort! Your " + goodThings.join(", ") + " are well measured.";
    }

    return "Cookie will be edible but needs adjustment — check the breakdown above.";
}
