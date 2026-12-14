#include "renderer/SpriteCompositor.h"
#include "customization/EquipmentVisuals.h"
#include <cmath>

namespace {
    Color mixColor(Color a, Color b, float t) {
        return {
            (unsigned char)(a.r + (b.r - a.r) * t),
            (unsigned char)(a.g + (b.g - a.g) * t),
            (unsigned char)(a.b + (b.b - a.b) * t),
            255
        };
    }

    // Back-layer quiver / scabbard / robe sash behind body
    void drawBackGear(const std::string& cls, float x, float by, float s, float bw,
                      const CharacterAppearance& app) {
        if (cls == "Archer") {
            // Leather quiver slung over back
            float qx = x - 16.0f * bw * s;
            float qy = by - 52.0f * s;
            DrawLineEx({ qx - 5.0f * s, qy }, { x + 8.0f * bw * s, by - 12.0f * s }, 5.0f * s, { 85, 52, 30, 255 });
            DrawRectanglePro({ qx, qy + 18.0f * s, 11.0f * s, 30.0f * s },
                             { 5.5f * s, 15.0f * s }, -22.0f, { 110, 68, 38, 255 });
            DrawRectanglePro({ qx, qy + 18.0f * s, 11.0f * s, 6.0f * s },
                             { 5.5f * s, 15.0f * s }, -22.0f, { 165, 130, 70, 255 });
            // 3 feathered arrow fletchings peeking out
            for (int i = -1; i <= 1; i++) {
                float fx = qx + (-7.0f + i * 3.5f) * s;
                float fy = qy - 2.0f * s;
                DrawLineEx({ fx, fy + 10.0f * s }, { fx - 4.0f * s, fy - 5.0f * s }, 2.0f * s, { 210, 195, 165, 255 });
                DrawTriangle({ fx - 4.0f * s, fy - 5.0f * s },
                             { fx - 9.0f * s, fy - 2.0f * s },
                             { fx - 3.0f * s, fy + 2.0f * s }, { 210, 65, 65, 255 });
            }
        } else if (cls == "Warrior") {
            // Sword scabbard peeking from hip/back
            DrawLineEx({ x - 10.0f * bw * s, by - 10.0f * s },
                       { x - 26.0f * bw * s, by + 16.0f * s }, 5.0f * s, { 70, 45, 30, 255 });
            DrawCircle((int)(x - 26.0f * bw * s), (int)(by + 16.0f * s), 3.0f * s, { 235, 190, 60, 255 });
        } else if (cls == "Mage") {
            // Flowing mystical sash tail
            DrawTriangle({ x - 12.0f * bw * s, by - 6.0f * s },
                         { x - 22.0f * bw * s, by + 24.0f * s },
                         { x - 4.0f * bw * s,  by + 20.0f * s }, app.outfitTrim());
        }
    }

    // Back hair volume drawn behind the head/face
    void drawHairBack(float x, float by, float s, const CharacterAppearance& app) {
        Color hair     = app.hairColor();
        Color hairDark = mixColor(hair, { 15, 12, 18, 255 }, 0.35f);

        if (app.hairStyle == 2) { // Long flowing locks behind shoulders
            DrawRectangle((int)(x - 18.0f * s), (int)(by - 60.0f * s), (int)(36.0f * s), (int)(30.0f * s), hairDark);
            DrawCircle((int)(x - 14.0f * s), (int)(by - 36.0f * s), 5.5f * s, hairDark);
            DrawCircle((int)(x + 14.0f * s), (int)(by - 36.0f * s), 5.5f * s, hairDark);
        }
        DrawCircle((int)x, (int)(by - 64.0f * s), 16.0f * s, hair);
    }

    // Front bangs / spikes / tufts drawn over forehead
    void drawHairFront(float x, float by, float s, const CharacterAppearance& app, bool underHat) {
        Color hair = app.hairColor();
        if (!underHat) {
            if (app.hairStyle == 1) { // Spiky
                DrawTriangle({ x - 13.0f * s, by - 70.0f * s }, { x - 4.0f * s, by - 73.0f * s }, { x - 12.0f * s, by - 88.0f * s }, hair);
                DrawTriangle({ x - 5.0f * s,  by - 73.0f * s }, { x + 5.0f * s, by - 73.0f * s }, { x,             by - 91.0f * s }, hair);
                DrawTriangle({ x + 4.0f * s,  by - 73.0f * s }, { x + 13.0f * s,by - 70.0f * s }, { x + 12.0f * s, by - 87.0f * s }, hair);
            } else {
                // Bangs framing forehead
                DrawRectangle((int)(x - 13.0f * s), (int)(by - 73.0f * s), (int)(26.0f * s), (int)(6.0f * s), hair);
                DrawTriangle({ x - 12.0f * s, by - 67.0f * s }, { x - 4.0f * s, by - 67.0f * s }, { x - 8.0f * s, by - 62.0f * s }, hair);
                DrawTriangle({ x,             by - 67.0f * s }, { x + 9.0f * s, by - 67.0f * s }, { x + 5.0f * s, by - 62.0f * s }, hair);
            }
            if (app.hairStyle == 2) {
                DrawRectangle((int)(x - 16.0f * s), (int)(by - 58.0f * s), (int)(4.5f * s), (int)(22.0f * s), hair);
                DrawRectangle((int)(x + 11.5f * s), (int)(by - 58.0f * s), (int)(4.5f * s), (int)(22.0f * s), hair);
            }
        } else {
            // Side tufts peeking out from under hood/hat
            DrawCircle((int)(x - 13.0f * s), (int)(by - 58.0f * s), 4.0f * s, hair);
            DrawCircle((int)(x + 13.0f * s), (int)(by - 58.0f * s), 4.0f * s, hair);
        }
    }

    // Expressive face (eyes, brows, mouth)
    void drawFace(float x, float by, float s, const CharacterAppearance& app) {
        Color eye = app.eyeColor();
        // Sclera & iris
        DrawCircle((int)(x - 5.5f * s), (int)(by - 57.0f * s), 3.2f * s, WHITE);
        DrawCircle((int)(x + 5.5f * s), (int)(by - 57.0f * s), 3.2f * s, WHITE);
        DrawCircle((int)(x - 4.8f * s), (int)(by - 57.0f * s), 2.1f * s, eye);
        DrawCircle((int)(x + 6.2f * s), (int)(by - 57.0f * s), 2.1f * s, eye);
        DrawCircle((int)(x - 4.5f * s), (int)(by - 57.5f * s), 0.9f * s, { 15, 15, 25, 255 });
        DrawCircle((int)(x + 6.5f * s), (int)(by - 57.5f * s), 0.9f * s, { 15, 15, 25, 255 });

        // Eyebrows & mouth based on facePreset
        Color browCol = mixColor(app.hairColor(), { 20, 15, 15, 255 }, 0.3f);
        if (app.facePreset == 2) { // Fierce
            DrawLineEx({ x - 9.0f * s, by - 63.0f * s }, { x - 2.0f * s, by - 60.0f * s }, 2.0f * s, browCol);
            DrawLineEx({ x + 9.0f * s, by - 63.0f * s }, { x + 2.0f * s, by - 60.0f * s }, 2.0f * s, browCol);
            DrawLineEx({ x - 3.5f * s, by - 49.0f * s }, { x + 4.0f * s, by - 50.0f * s }, 1.8f * s, { 120, 65, 55, 255 });
        } else if (app.facePreset == 1) { // Calm
            DrawLineEx({ x - 9.0f * s, by - 62.0f * s }, { x - 2.0f * s, by - 62.0f * s }, 1.6f * s, browCol);
            DrawLineEx({ x + 2.0f * s, by - 62.0f * s }, { x + 9.0f * s, by - 62.0f * s }, 1.6f * s, browCol);
            DrawLineEx({ x - 3.0f * s, by - 50.0f * s }, { x + 3.0f * s, by - 49.0f * s }, 1.5f * s, { 135, 75, 65, 255 });
        } else { // Determined
            DrawLineEx({ x - 9.0f * s, by - 62.5f * s }, { x - 2.0f * s, by - 61.0f * s }, 1.8f * s, browCol);
            DrawLineEx({ x + 9.0f * s, by - 62.5f * s }, { x + 2.0f * s, by - 61.0f * s }, 1.8f * s, browCol);
            DrawLineEx({ x - 3.0f * s, by - 50.0f * s }, { x + 3.0f * s, by - 50.0f * s }, 1.7f * s, { 130, 70, 60, 255 });
        }
    }

    // Class-specific headgear
    void drawHeadgear(const std::string& cls, float x, float by, float s, const CharacterAppearance& app) {
        if (cls == "Warrior") {
            // Plumed Knight Helmet
            DrawCircle((int)x, (int)(by - 63.0f * s), 17.5f * s, { 170, 180, 195, 255 });
            DrawCircleLines((int)x, (int)(by - 63.0f * s), 17.5f * s, { 60, 70, 88, 255 });
            DrawRectangle((int)(x - 16.0f * s), (int)(by - 63.0f * s), (int)(32.0f * s), (int)(17.0f * s), { 145, 155, 172, 255 });
            DrawRectangleLines((int)(x - 16.0f * s), (int)(by - 63.0f * s), (int)(32.0f * s), (int)(17.0f * s), { 55, 65, 82, 255 });
            // Visor slit & glowing eyes
            DrawRectangle((int)(x - 11.0f * s), (int)(by - 59.0f * s), (int)(22.0f * s), (int)(6.0f * s), { 18, 20, 28, 255 });
            DrawRectangle((int)(x - 8.0f * s),  (int)(by - 57.5f * s), (int)(5.5f * s), (int)(3.0f * s), app.eyeColor());
            DrawRectangle((int)(x + 2.5f * s), (int)(by - 57.5f * s), (int)(5.5f * s), (int)(3.0f * s), app.eyeColor());
            // Plume crest matching cape accent
            DrawTriangle({ x - 6.0f * s, by - 82.0f * s },
                         { x + 6.0f * s, by - 82.0f * s },
                         { x,            by - 68.0f * s }, app.capeColor());
            DrawCircle((int)(x - 2.0f * s), (int)(by - 82.0f * s), 6.5f * s, app.capeColor());
            DrawCircle((int)(x - 7.0f * s), (int)(by - 80.0f * s), 4.5f * s, app.capeTrimColor());
        } else if (cls == "Mage") {
            // Wide-brimmed Pointed Wizard Hat
            Color hatCol  = mixColor(app.outfitColor(), { 40, 20, 70, 255 }, 0.35f);
            Color hatTrim = { 245, 198, 65, 255 };
            DrawEllipse((int)x, (int)(by - 66.0f * s), 25.0f * s, 6.0f * s, hatCol);
            DrawTriangle({ x - 18.0f * s, by - 66.0f * s },
                         { x + 18.0f * s, by - 66.0f * s },
                         { x + 7.0f * s,  by - 104.0f * s }, hatCol);
            DrawTriangle({ x + 7.0f * s,  by - 104.0f * s },
                         { x + 14.0f * s, by - 95.0f * s },
                         { x + 2.0f * s,  by - 90.0f * s }, app.capeTrimColor());
            DrawRectangle((int)(x - 16.0f * s), (int)(by - 69.0f * s), (int)(32.0f * s), (int)(5.5f * s), hatTrim);
            DrawRectangle((int)(x - 4.0f * s),  (int)(by - 71.0f * s), (int)(8.0f * s),  (int)(9.0f * s),  { 255, 240, 95, 255 });
        } else if (cls == "Archer") {
            // Forest Ranger Hood + Feather
            Color hoodCol  = app.capeColor();
            Color hoodTrim = app.capeTrimColor();
            DrawCircle((int)x, (int)(by - 63.0f * s), 17.0f * s, hoodCol);
            DrawTriangle({ x - 17.0f * s, by - 67.0f * s },
                         { x + 17.0f * s, by - 67.0f * s },
                         { x - 2.0f * s,  by - 87.0f * s }, hoodCol);
            DrawLineEx({ x - 15.0f * s, by - 62.0f * s }, { x, by - 76.0f * s }, 2.2f * s, hoodTrim);
            DrawLineEx({ x + 15.0f * s, by - 62.0f * s }, { x, by - 76.0f * s }, 2.2f * s, hoodTrim);
            // Side feather plume
            DrawLineEx({ x + 10.0f * s, by - 69.0f * s }, { x + 24.0f * s, by - 89.0f * s }, 3.2f * s, { 230, 75, 75, 255 });
            DrawLineEx({ x + 16.0f * s, by - 78.0f * s }, { x + 24.0f * s, by - 89.0f * s }, 2.0f * s, { 255, 225, 110, 255 });
        }
    }

    // Class-specific off-hand & main-hand weapon gear (supports facing + real-time swing/guard)
    void drawClassWeapons(const std::string& cls, int weaponTier, float x, float by, float s, float bw,
                          float time, Color bootCol, const CharacterAppearance& app, const HeroPose& pose) {
        float dir = (pose.facing < 0) ? -1.0f : 1.0f;

        // Compute swing angle in degrees (positive = forward swing toward facing direction)
        float swingDeg = 0.0f;
        if (pose.swingState == SwingState::WINDUP) {
            swingDeg = -38.0f * pose.swingProgress;
        } else if (pose.swingState == SwingState::SWING) {
            swingDeg = -38.0f + 128.0f * pose.swingProgress;
        } else if (pose.swingState == SwingState::RECOVERY) {
            swingDeg = 90.0f * (1.0f - pose.swingProgress);
        }

        if (cls == "Warrior") {
            // Left/Off-hand + Ornate Kite Shield (moves forward when guarding)
            float shieldForward = pose.guarding ? (dir * 26.0f * s) : (-dir * 23.0f * bw * s - dir * 5.0f * s);
            float sx = x - dir * 23.0f * bw * s;
            if (!pose.guarding) {
                DrawRectangle((int)(sx - 4.5f * s), (int)(by - 38.0f * s), (int)(9.0f * s), (int)(22.0f * s), { 45, 52, 68, 255 });
            }
            float shX = x + shieldForward - 11.0f * s;
            float shY = by - 36.0f * s;
            DrawRectangle((int)shX, (int)shY, (int)(22.0f * s), (int)(20.0f * s), app.capeColor());
            DrawTriangle({ shX, shY + 20.0f * s },
                         { shX + 22.0f * s, shY + 20.0f * s },
                         { shX + 11.0f * s, shY + 45.0f * s }, mixColor(app.capeColor(), BLACK, 0.25f));
            DrawRectangleLinesEx({ shX, shY, 22.0f * s, 20.0f * s }, pose.guarding ? 3.0f * s : 2.0f * s,
                                 pose.guarding ? Color{ 100, 235, 255, 255 } : Color{ 245, 200, 65, 255 });
            DrawTriangleLines({ shX, shY + 20.0f * s },
                              { shX + 22.0f * s, shY + 20.0f * s },
                              { shX + 11.0f * s, shY + 45.0f * s },
                              pose.guarding ? Color{ 100, 235, 255, 255 } : Color{ 245, 200, 65, 255 });
            DrawRectangle((int)(shX + 9.0f * s),  (int)(shY + 5.0f * s),  (int)(4.0f * s),  (int)(22.0f * s), { 245, 200, 65, 255 });
            DrawRectangle((int)(shX + 4.0f * s),  (int)(shY + 11.0f * s), (int)(14.0f * s), (int)(4.0f * s),  { 245, 200, 65, 255 });

            // Right arm + Rotated Broadsword
            float ax = x + dir * 16.0f * bw * s;
            DrawRectangle((int)(ax - 4.5f * s), (int)(by - 38.0f * s), (int)(9.0f * s), (int)(22.0f * s), { 45, 52, 68, 255 });
            DrawCircle((int)ax, (int)(by - 16.0f * s), 5.0f * s, bootCol);

            float wx = ax + dir * 4.0f * s;
            float wy = by - 17.0f * s;
            float bladeLen = (52.0f + weaponTier * 5.0f) * s;
            float bladeW   = (8.5f + weaponTier * 0.8f) * s;
            Color bladeCol = EquipmentVisuals::bladeColor(weaponTier);
            Color guardCol = EquipmentVisuals::guardColor(weaponTier);

            float rad = swingDeg * DEG2RAD;
            Vector2 fwd  = { dir * sinf(rad), -cosf(rad) };
            Vector2 perp = { -fwd.y, fwd.x };

            Vector2 pommel = { wx - fwd.x * 14.0f * s, wy - fwd.y * 14.0f * s };
            Vector2 tip    = { wx + fwd.x * (bladeLen + 10.0f * s), wy + fwd.y * (bladeLen + 10.0f * s) };
            Vector2 base   = { wx + fwd.x * 3.0f * s, wy + fwd.y * 3.0f * s };

            DrawLineEx(pommel, base, 5.2f * s, { 75, 45, 28, 255 });
            DrawCircle((int)pommel.x, (int)pommel.y, 4.2f * s, guardCol);
            DrawLineEx({ wx - perp.x * 11.0f * s, wy - perp.y * 11.0f * s },
                       { wx + perp.x * 11.0f * s, wy + perp.y * 11.0f * s }, 4.5f * s, guardCol);
            DrawLineEx(base, { wx + fwd.x * bladeLen, wy + fwd.y * bladeLen }, bladeW, bladeCol);
            DrawLineEx(base, { wx + fwd.x * bladeLen, wy + fwd.y * bladeLen }, 1.6f * s, { 135, 148, 165, 255 });
            DrawTriangle({ wx + fwd.x * bladeLen - perp.x * bladeW * 0.5f, wy + fwd.y * bladeLen - perp.y * bladeW * 0.5f },
                         { wx + fwd.x * bladeLen + perp.x * bladeW * 0.5f, wy + fwd.y * bladeLen + perp.y * bladeW * 0.5f },
                         tip, { 248, 252, 255, 255 });

            // Crescent sword slash arc during SWING
            if (pose.swingState == SwingState::SWING) {
                float arcStart = (dir > 0) ? -45.0f : 135.0f;
                float arcEnd   = (dir > 0) ? (60.0f * pose.swingProgress + 15.0f) : (225.0f - 60.0f * pose.swingProgress);
                DrawRing({ wx, wy }, bladeLen * 0.65f, bladeLen * 1.05f, arcStart, arcEnd, 14, { 235, 245, 255, 165 });
            }
        } else if (cls == "Mage") {
            // Off-hand Arcane Grimoire
            float lx = x - dir * 21.0f * bw * s;
            DrawRectangle((int)(lx - 4.5f * s), (int)(by - 38.0f * s), (int)(9.0f * s), (int)(20.0f * s), app.outfitColor());
            DrawCircle((int)lx, (int)(by - 17.0f * s), 4.5f * s, app.skinTone());
            float bx = lx - 8.5f * s;
            float bky = by - 26.0f * s;
            DrawRectangle((int)bx, (int)bky, (int)(17.0f * s), (int)(20.0f * s), { 105, 42, 65, 255 });
            DrawRectangleLinesEx({ bx, bky, 17.0f * s, 20.0f * s }, 1.8f * s, { 245, 200, 65, 255 });
            DrawRectangle((int)(bx + 3.0f * s), (int)(bky + 3.0f * s), (int)(11.0f * s), (int)(14.0f * s), { 238, 225, 190, 255 });
            DrawCircle((int)(bx + 8.5f * s), (int)(bky + 10.0f * s), 3.0f * s, { 180, 90, 255, 220 });

            // Main-hand Magic Staff (thrusts forward during SWING)
            float thrust = (pose.swingState == SwingState::SWING) ? (dir * 14.0f * s) :
                           (pose.swingState == SwingState::WINDUP) ? (-dir * 6.0f * s) : 0.0f;
            float ax = x + dir * 18.0f * bw * s + thrust;
            DrawRectangle((int)(ax - 4.5f * s), (int)(by - 38.0f * s), (int)(9.0f * s), (int)(20.0f * s), app.outfitColor());
            DrawCircle((int)ax, (int)(by - 17.0f * s), 4.5f * s, app.skinTone());

            float sxTop = ax + dir * 7.0f * s;
            float sxBot = ax + dir * 2.0f * s;
            float syTop = by - 68.0f * s;
            float syBot = by + 22.0f * s;
            DrawLineEx({ sxBot, syBot }, { sxTop, syTop }, 5.2f * s, { 110, 68, 36, 255 });
            DrawLineEx({ sxBot - 1.0f * s, syBot }, { sxTop - 1.0f * s, syTop }, 1.8f * s, { 145, 95, 52, 255 });
            DrawLineEx({ sxTop, syTop }, { sxTop - 7.0f * s, syTop - 10.0f * s }, 3.5f * s, { 95, 58, 30, 255 });
            DrawLineEx({ sxTop, syTop }, { sxTop + 7.0f * s, syTop - 10.0f * s }, 3.5f * s, { 95, 58, 30, 255 });

            float pulse = (pose.swingState == SwingState::SWING) ? 1.45f : (0.85f + 0.2f * sinf(time * 4.5f));
            Color orbOuter = EquipmentVisuals::orbGlowColor(weaponTier);
            Color orbCore  = EquipmentVisuals::orbCoreColor(weaponTier);
            DrawCircle((int)sxTop, (int)(syTop - 11.0f * s), 13.0f * s * pulse, orbOuter);
            DrawCircle((int)sxTop, (int)(syTop - 11.0f * s), 7.5f * s, orbCore);
            DrawCircle((int)(sxTop - 2.0f * s), (int)(syTop - 13.0f * s), 3.0f * s, { 255, 250, 210, 255 });
            float ox = sxTop + cosf(time * 4.0f) * 11.0f * s;
            float oy = (syTop - 11.0f * s) + sinf(time * 4.0f) * 6.0f * s;
            DrawCircle((int)ox, (int)oy, 2.2f * s, { 255, 240, 120, 255 });

            if (pose.guarding) {
                DrawRing({ x + dir * 24.0f * s, by - 28.0f * s }, 22.0f * s, 27.0f * s,
                         (dir > 0) ? -75.0f : 105.0f, (dir > 0) ? 75.0f : 255.0f, 12, { 100, 220, 255, 175 });
            }
        } else if (cls == "Archer") {
            float lx = x - dir * 19.0f * bw * s;
            DrawRectangle((int)(lx - 4.0f * s), (int)(by - 38.0f * s), (int)(8.0f * s), (int)(20.0f * s), app.outfitColor());
            DrawRectangle((int)(lx - 4.5f * s), (int)(by - 25.0f * s), (int)(9.0f * s), (int)(8.0f * s), { 95, 60, 34, 255 });
            DrawCircle((int)lx, (int)(by - 16.0f * s), 4.2f * s, app.skinTone());

            float rx = x + dir * 17.0f * bw * s;
            DrawRectangle((int)(rx - 4.2f * s), (int)(by - 38.0f * s), (int)(8.5f * s), (int)(21.0f * s), app.outfitColor());
            DrawRectangle((int)(rx - 4.7f * s), (int)(by - 25.0f * s), (int)(9.5f * s), (int)(8.0f * s), { 95, 60, 34, 255 });
            DrawCircle((int)rx, (int)(by - 16.0f * s), 4.2f * s, app.skinTone());

            float bowX = rx + dir * 11.0f * s;
            float bowY = by - 22.0f * s;
            Color wood = EquipmentVisuals::bowWoodColor(weaponTier);

            Vector2 topTip = { bowX - dir * 6.0f * s, bowY - 34.0f * s };
            Vector2 topMid = { bowX + dir * 7.0f * s, bowY - 17.0f * s };
            Vector2 grip   = { bowX + dir * 9.0f * s, bowY };
            Vector2 botMid = { bowX + dir * 7.0f * s, bowY + 17.0f * s };
            Vector2 botTip = { bowX - dir * 6.0f * s, bowY + 34.0f * s };

            DrawLineEx(topTip, topMid, 3.8f * s, wood);
            DrawLineEx(topMid, grip,   4.4f * s, wood);
            DrawLineEx(grip,   botMid, 4.4f * s, wood);
            DrawLineEx(botMid, botTip, 3.8f * s, wood);
            DrawLineEx({ grip.x, grip.y - 5.0f * s }, { grip.x, grip.y + 5.0f * s }, 5.5f * s, { 65, 40, 22, 255 });

            float drawPull = (pose.swingState == SwingState::WINDUP) ? (18.0f * pose.swingProgress) : 11.0f;
            Vector2 nockPt = { bowX - dir * drawPull * s, bowY - 2.0f * s };
            DrawLineEx(topTip, nockPt, 1.5f * s, { 225, 225, 235, 230 });
            DrawLineEx(nockPt, botTip, 1.5f * s, { 225, 225, 235, 230 });

            if (pose.swingState != SwingState::SWING) {
                Vector2 headPt = { bowX + dir * 24.0f * s, bowY - 2.0f * s };
                DrawLineEx(nockPt, headPt, 2.3f * s, { 195, 165, 115, 255 });
                DrawTriangle({ nockPt.x, nockPt.y },
                             { nockPt.x + dir * 6.0f * s, nockPt.y },
                             { nockPt.x - dir * 2.0f * s, nockPt.y - 4.5f * s }, { 225, 65, 65, 255 });
                DrawTriangle({ nockPt.x, nockPt.y },
                             { nockPt.x + dir * 6.0f * s, nockPt.y },
                             { nockPt.x - dir * 2.0f * s, nockPt.y + 4.5f * s }, { 225, 65, 65, 255 });
                DrawTriangle({ headPt.x, headPt.y - 4.2f * s },
                             { headPt.x, headPt.y + 4.2f * s },
                             { headPt.x + dir * 9.0f * s, headPt.y }, { 230, 238, 248, 255 });
            }
            if (pose.guarding) {
                DrawRing({ x + dir * 22.0f * s, by - 28.0f * s }, 22.0f * s, 27.0f * s,
                         (dir > 0) ? -75.0f : 105.0f, (dir > 0) ? 75.0f : 255.0f, 12, { 110, 240, 150, 175 });
            }
        }
    }
}

void SpriteCompositor::drawHero(const Hero& hero, int x, int y, float scale,
                                const std::string& classOverride, const HeroPose& pose) {
    std::string cls = classOverride.empty() ? hero.cls : classOverride;
    CharacterAppearance app = classOverride.empty()
        ? hero.appearance
        : CharacterAppearance::defaultForClass(cls);

    float s  = scale;
    float bw = app.bodyWidthScale();
    float time = (float)GetTime();
    float bob  = sinf(time * 3.5f) * 2.0f * s;
    float by   = (float)y + bob;
    float fx   = (float)x;

    // 1. Ground shadow
    DrawEllipse(x, (int)(y + 27.0f * s), 34.0f * bw * s, 9.5f * s, { 0, 0, 0, 115 });

    // 2. Flowing Cape (behind character)
    Color capeCol  = app.capeColor();
    Color capeTrim = app.capeTrimColor();
    float sway = sinf(time * 2.8f) * 2.5f * s;
    DrawTriangle({ fx - 17.0f * bw * s, by - 40.0f * s },
                 { fx - 32.0f * bw * s + sway, by + 18.0f * s },
                 { fx - 6.0f  * bw * s + sway * 0.5f, by + 22.0f * s }, capeCol);
    DrawLineEx({ fx - 32.0f * bw * s + sway, by + 18.0f * s },
               { fx - 6.0f  * bw * s + sway * 0.5f, by + 22.0f * s }, 2.2f * s, capeTrim);

    // 3. Back Gear (Quiver / Scabbard / Sash)
    drawBackGear(cls, fx, by, s, bw, app);

    // 4. Legs, Greaves & Detailed Boots
    Color legCol = { 36, 42, 54, 255 };
    DrawRectangle((int)(fx - 14.0f * bw * s), (int)(by - 4.0f * s), (int)(10.5f * bw * s), (int)(22.0f * s), legCol);
    DrawRectangle((int)(fx + 3.5f  * bw * s), (int)(by - 4.0f * s), (int)(10.5f * bw * s), (int)(22.0f * s), legCol);

    Color bootCol = (hero.armor >= 2) ? Color{ 148, 158, 174, 255 } : Color{ 82, 52, 34, 255 };
    DrawRectangle((int)(fx - 16.0f * bw * s), (int)(by + 13.0f * s), (int)(13.5f * bw * s), (int)(14.0f * s), bootCol);
    DrawRectangle((int)(fx + 2.5f  * bw * s), (int)(by + 13.0f * s), (int)(13.5f * bw * s), (int)(14.0f * s), bootCol);
    // Boot cuffs & soles
    DrawRectangle((int)(fx - 16.5f * bw * s), (int)(by + 12.0f * s), (int)(14.5f * bw * s), (int)(3.5f * s), mixColor(bootCol, WHITE, 0.25f));
    DrawRectangle((int)(fx + 2.0f  * bw * s), (int)(by + 12.0f * s), (int)(14.5f * bw * s), (int)(3.5f * s), mixColor(bootCol, WHITE, 0.25f));
    DrawRectangle((int)(fx - 16.0f * bw * s), (int)(by + 24.0f * s), (int)(15.0f * bw * s), (int)(4.0f * s), { 24, 20, 18, 255 });
    DrawRectangle((int)(fx + 2.5f  * bw * s), (int)(by + 24.0f * s), (int)(15.0f * bw * s), (int)(4.0f * s), { 24, 20, 18, 255 });

    // 5. Torso & Armor Cuirass / Tunic (blends outfitColor with equipped armor tier)
    Color armorCol  = EquipmentVisuals::armorPrimary(hero.armor, app.outfitColor());
    Color armorHigh = EquipmentVisuals::armorHighlight(hero.armor, app.outfitTrim());

    float torsoW = 32.0f * bw * s;
    float torsoX = fx - torsoW * 0.5f;
    DrawRectangle((int)torsoX, (int)(by - 44.0f * s), (int)torsoW, (int)(42.0f * s), armorCol);
    DrawRectangleLinesEx({ torsoX, by - 44.0f * s, torsoW, 42.0f * s }, 1.6f * s, { 22, 24, 34, 255 });
    DrawRectangle((int)(torsoX + 3.0f * s), (int)(by - 41.0f * s), (int)(5.5f * s), (int)(36.0f * s), armorHigh);

    // Chest emblem / trim collar
    DrawTriangle({ fx - 8.0f * bw * s, by - 44.0f * s },
                 { fx + 8.0f * bw * s, by - 44.0f * s },
                 { fx,                 by - 33.0f * s }, app.capeTrimColor());
    if (cls == "Mage") {
        DrawCircle((int)fx, (int)(by - 28.0f * s), 4.0f * s, { 255, 215, 80, 255 });
    }

    // Belt, Gold Buckle & Side Pouch
    DrawRectangle((int)torsoX, (int)(by - 7.0f * s), (int)torsoW, (int)(7.0f * s), { 45, 28, 18, 255 });
    DrawRectangle((int)(fx - 4.5f * s), (int)(by - 9.0f * s), (int)(9.0f * s), (int)(11.0f * s), { 255, 200, 60, 255 });
    DrawRectangle((int)(fx - 2.0f * s), (int)(by - 7.0f * s), (int)(4.0f * s), (int)(7.0f * s),  { 25, 14, 8, 255 });
    DrawRectangle((int)(torsoX + torsoW - 8.0f * s), (int)(by - 4.0f * s), (int)(7.0f * s), (int)(8.0f * s), { 95, 62, 34, 255 });

    // Pauldrons / Shoulder Mantle
    DrawCircle((int)(fx - 17.5f * bw * s), (int)(by - 40.0f * s), 8.5f * s, armorCol);
    DrawCircleLines((int)(fx - 17.5f * bw * s), (int)(by - 40.0f * s), 8.5f * s, armorHigh);
    DrawCircle((int)(fx + 17.5f * bw * s), (int)(by - 40.0f * s), 8.5f * s, armorCol);
    DrawCircleLines((int)(fx + 17.5f * bw * s), (int)(by - 40.0f * s), 8.5f * s, armorHigh);

    // 6. Head, Hair, Face & Optional Class Headgear
    if (!app.showHeadgear || cls != "Warrior") {
        drawHairBack(fx, by, s, app);
    }
    DrawCircle((int)fx, (int)(by - 57.0f * s), 14.5f * s, app.skinTone());

    if (!app.showHeadgear || cls != "Warrior") {
        drawFace(fx, by, s, app);
        drawHairFront(fx, by, s, app, app.showHeadgear);
    }
    if (app.showHeadgear) {
        drawHeadgear(cls, fx, by, s, app);
    }

    // 7. Arms & Signature Class Weapons (Warrior Sword+Shield, Mage Staff+Book, Archer Bow+Arrow)
    int weaponTier = classOverride.empty() ? hero.weapon : 1;
    drawClassWeapons(cls, weaponTier, fx, by, s, bw, time, bootCol, app, pose);
}

void SpriteCompositor::drawEnemy(const Enemy& e, int x, int y, float scale, bool hitFlash, bool windingUp) {
    float s    = scale;
    float time = (float)GetTime();
    float bob  = sinf(time * 3.0f + 1.0f) * 2.5f * s;
    float by   = (float)y + bob;
    float fx   = (float)x + (hitFlash ? 5.0f : 0.0f);

    // 1. Shadow
    float shadowRad = (e.rank == "Boss") ? 46.0f : (e.rank == "JACKPOT" ? 34.0f : 32.0f);
    DrawEllipse(x, (int)(y + 26.0f * s), shadowRad * s, 10.0f * s, { 0, 0, 0, 110 });

    // Windup telegraph aura
    if (windingUp) {
        float pulse = 1.0f + 0.14f * sinf(time * 24.0f);
        DrawCircle((int)fx, (int)(by - 28.0f * s), 44.0f * s * pulse, { 240, 50, 50, 55 });
        DrawCircleLines((int)fx, (int)(by - 28.0f * s), 44.0f * s * pulse, { 255, 90, 60, 220 });
    }

    if (e.name == "Golden Mimic") {
        DrawRectangle((int)(fx - 30.0f * s), (int)(by - 10.0f * s), (int)(60.0f * s), (int)(34.0f * s), { 190, 140, 20, 255 });
        DrawRectangleLinesEx({ fx - 30.0f * s, by - 10.0f * s, 60.0f * s, 34.0f * s }, 2.0f, { 255, 200, 60, 255 });
        DrawRectangle((int)(fx - 26.0f * s), (int)(by - 6.0f * s),  (int)(52.0f * s), (int)(26.0f * s), { 120, 75, 30, 255 });
        DrawRectangle((int)(fx - 6.0f * s),  (int)(by - 8.0f * s),  (int)(12.0f * s), (int)(14.0f * s), { 255, 200, 60, 255 });
        DrawCircle((int)fx, (int)by, 3.0f * s, BLACK);

        DrawRectangle((int)(fx - 28.0f * s), (int)(by - 28.0f * s), (int)(56.0f * s), (int)(20.0f * s), { 80, 10, 25, 255 });
        DrawTriangle({ fx - 6.0f * s,  by - 12.0f * s },
                     { fx + 6.0f * s,  by - 12.0f * s },
                     { fx - 14.0f * s, by + 6.0f * s }, { 180, 50, 160, 255 });

        for (int i = 0; i < 5; i++) {
            float tx = fx + (-24.0f + i * 10.0f) * s;
            DrawTriangle({ tx, by - 28.0f * s }, { tx + 8.0f * s, by - 28.0f * s }, { tx + 4.0f * s, by - 18.0f * s }, { 235, 235, 245, 255 });
            DrawTriangle({ tx, by - 10.0f * s }, { tx + 8.0f * s, by - 10.0f * s }, { tx + 4.0f * s, by - 18.0f * s }, { 235, 235, 245, 255 });
        }

        DrawTriangle({ fx - 32.0f * s, by - 26.0f * s },
                     { fx + 32.0f * s, by - 26.0f * s },
                     { fx + 26.0f * s, by - 48.0f * s }, { 255, 200, 60, 255 });
        DrawRectangle((int)(fx - 30.0f * s), (int)(by - 44.0f * s), (int)(56.0f * s), (int)(16.0f * s), { 190, 140, 20, 255 });
        DrawRectangleLinesEx({ fx - 30.0f * s, by - 44.0f * s, 56.0f * s, 16.0f * s }, 2.0f, { 255, 240, 80, 255 });

        DrawCircle((int)(fx - 12.0f * s), (int)(by - 36.0f * s), 4.0f * s, { 220, 60, 60, 255 });
        DrawCircle((int)(fx + 12.0f * s), (int)(by - 36.0f * s), 4.0f * s, { 220, 60, 60, 255 });
        DrawCircle((int)(fx - 12.0f * s), (int)(by - 36.0f * s), 2.0f * s, { 255, 240, 80, 255 });
        DrawCircle((int)(fx + 12.0f * s), (int)(by - 36.0f * s), 2.0f * s, { 255, 240, 80, 255 });

        DrawCircle((int)(fx - 24.0f * s), (int)(by + 18.0f * s), 4.0f * s, { 255, 200, 60, 255 });
        DrawCircle((int)(fx + 22.0f * s), (int)(by + 19.0f * s), 4.0f * s, { 255, 200, 60, 255 });
        DrawCircle((int)(fx + 28.0f * s), (int)(by + 21.0f * s), 3.0f * s, { 255, 240, 80, 255 });
    } else if (e.name == "Slime") {
        Color slimeCol = { 50, 200, 120, 220 };
        DrawCircle((int)fx, (int)(by - 12.0f * s), 28.0f * s, slimeCol);
        DrawRectangle((int)(fx - 26.0f * s), (int)(by - 14.0f * s), (int)(52.0f * s), (int)(34.0f * s), slimeCol);
        DrawTriangle({ fx - 20.0f * s, by - 28.0f * s },
                     { fx + 20.0f * s, by - 28.0f * s },
                     { fx,             by - 46.0f * s }, slimeCol);
        DrawCircle((int)fx, (int)(by - 8.0f * s), 10.0f * s, { 140, 255, 180, 240 });
        DrawCircle((int)(fx - 10.0f * s), (int)(by - 18.0f * s), 6.0f * s, WHITE);
        DrawCircle((int)(fx + 10.0f * s), (int)(by - 18.0f * s), 6.0f * s, WHITE);
        DrawCircle((int)(fx - 9.0f * s),  (int)(by - 18.0f * s), 3.0f * s, { 15, 60, 40, 255 });
        DrawCircle((int)(fx + 11.0f * s), (int)(by - 18.0f * s), 3.0f * s, { 15, 60, 40, 255 });
        DrawCircle((int)(fx - 12.0f * s), (int)(by - 26.0f * s), 4.0f * s, { 255, 255, 255, 180 });
    } else if (e.name == "Goblin") {
        Color gobSkin = { 85, 145, 60, 255 };
        DrawRectangle((int)(fx - 14.0f * s), (int)(by - 26.0f * s), (int)(28.0f * s), (int)(32.0f * s), { 90, 60, 40, 255 });
        DrawRectangle((int)(fx - 12.0f * s), (int)(by + 6.0f * s),  (int)(10.0f * s), (int)(18.0f * s), gobSkin);
        DrawRectangle((int)(fx + 2.0f * s),  (int)(by + 6.0f * s),  (int)(10.0f * s), (int)(18.0f * s), gobSkin);
        DrawCircle((int)fx, (int)(by - 44.0f * s), 16.0f * s, gobSkin);
        DrawTriangle({ fx - 14.0f * s, by - 46.0f * s }, { fx - 14.0f * s, by - 38.0f * s }, { fx - 32.0f * s, by - 50.0f * s }, gobSkin);
        DrawTriangle({ fx + 14.0f * s, by - 46.0f * s }, { fx + 14.0f * s, by - 38.0f * s }, { fx + 32.0f * s, by - 50.0f * s }, gobSkin);
        DrawCircle((int)(fx - 6.0f * s), (int)(by - 44.0f * s), 4.0f * s, { 255, 240, 80, 255 });
        DrawCircle((int)(fx + 6.0f * s), (int)(by - 44.0f * s), 4.0f * s, { 255, 240, 80, 255 });
        DrawCircle((int)(fx - 6.0f * s), (int)(by - 44.0f * s), 2.0f * s, { 220, 60, 60, 255 });
        DrawCircle((int)(fx + 6.0f * s), (int)(by - 44.0f * s), 2.0f * s, { 220, 60, 60, 255 });
        DrawRectangle((int)(fx - 24.0f * s), (int)(by - 20.0f * s), (int)(8.0f * s), (int)(16.0f * s), gobSkin);
        DrawLineEx({ fx - 22.0f * s, by - 10.0f * s }, { fx - 38.0f * s, by - 34.0f * s }, 4.0f * s, { 190, 200, 215, 255 });
    } else if (e.name == "Skeleton") {
        Color boneCol = { 225, 220, 205, 255 };
        DrawRectangle((int)(fx - 10.0f * s), (int)(by + 2.0f * s),  (int)(6.0f * s),  (int)(22.0f * s), boneCol);
        DrawRectangle((int)(fx + 4.0f * s),  (int)(by + 2.0f * s),  (int)(6.0f * s),  (int)(22.0f * s), boneCol);
        DrawRectangle((int)(fx - 3.0f * s),  (int)(by - 22.0f * s), (int)(6.0f * s),  (int)(24.0f * s), boneCol);
        DrawRectangle((int)(fx - 14.0f * s), (int)(by - 20.0f * s), (int)(28.0f * s), (int)(4.0f * s),  boneCol);
        DrawRectangle((int)(fx - 12.0f * s), (int)(by - 14.0f * s), (int)(24.0f * s), (int)(4.0f * s),  boneCol);
        DrawRectangle((int)(fx - 10.0f * s), (int)(by - 8.0f * s),  (int)(20.0f * s), (int)(4.0f * s),  boneCol);
        DrawCircle((int)fx, (int)(by - 44.0f * s), 16.0f * s, boneCol);
        DrawRectangle((int)(fx - 8.0f * s), (int)(by - 34.0f * s), (int)(16.0f * s), (int)(8.0f * s), boneCol);
        DrawCircle((int)(fx - 6.0f * s), (int)(by - 44.0f * s), 4.0f * s, BLACK);
        DrawCircle((int)(fx + 6.0f * s), (int)(by - 44.0f * s), 4.0f * s, BLACK);
        DrawCircle((int)(fx - 6.0f * s), (int)(by - 44.0f * s), 2.0f * s, { 60, 200, 220, 255 });
        DrawCircle((int)(fx + 6.0f * s), (int)(by - 44.0f * s), 2.0f * s, { 60, 200, 220, 255 });
        DrawLineEx({ fx - 18.0f * s, by - 6.0f * s }, { fx - 30.0f * s, by - 36.0f * s }, 3.5f * s, { 140, 120, 110, 255 });
    } else if (e.rank == "Boss") {
        Color bossCol = (e.name == "Dragon") ? Color{ 190, 45, 45, 255 } :
                        (e.name == "Lich")   ? Color{ 60, 25, 90, 255 } :
                                               Color{ 35, 30, 40, 255 };
        DrawTriangle({ fx - 20.0f * s, by - 50.0f * s }, { fx - 68.0f * s, by - 90.0f * s }, { fx - 48.0f * s, by - 10.0f * s }, { 80, 20, 30, 255 });
        DrawTriangle({ fx + 20.0f * s, by - 50.0f * s }, { fx + 68.0f * s, by - 90.0f * s }, { fx + 48.0f * s, by - 10.0f * s }, { 80, 20, 30, 255 });
        DrawLineEx({ fx - 20.0f * s, by - 50.0f * s }, { fx - 68.0f * s, by - 90.0f * s }, 3.0f * s, { 220, 60, 60, 255 });
        DrawLineEx({ fx + 20.0f * s, by - 50.0f * s }, { fx + 68.0f * s, by - 90.0f * s }, 3.0f * s, { 220, 60, 60, 255 });

        DrawRectangle((int)(fx - 20.0f * s), (int)(by - 46.0f * s), (int)(40.0f * s), (int)(52.0f * s), bossCol);
        DrawRectangleLinesEx({ fx - 20.0f * s, by - 46.0f * s, 40.0f * s, 52.0f * s }, 2.0f, { 220, 60, 60, 255 });
        DrawRectangle((int)(fx - 18.0f * s), (int)(by + 6.0f * s),  (int)(14.0f * s), (int)(20.0f * s), bossCol);
        DrawRectangle((int)(fx + 4.0f * s),  (int)(by + 6.0f * s),  (int)(14.0f * s), (int)(20.0f * s), bossCol);

        DrawCircle((int)fx, (int)(by - 64.0f * s), 20.0f * s, bossCol);
        DrawCircleLines((int)fx, (int)(by - 64.0f * s), 20.0f * s, { 220, 60, 60, 255 });
        DrawTriangle({ fx - 16.0f * s, by - 74.0f * s }, { fx - 6.0f * s,  by - 74.0f * s }, { fx - 30.0f * s, by - 104.0f * s }, { 25, 20, 25, 255 });
        DrawTriangle({ fx + 6.0f * s,  by - 74.0f * s }, { fx + 16.0f * s, by - 74.0f * s }, { fx + 30.0f * s, by - 104.0f * s }, { 25, 20, 25, 255 });

        DrawCircle((int)(fx - 8.0f * s), (int)(by - 64.0f * s), 5.0f * s, { 220, 60, 60, 255 });
        DrawCircle((int)(fx + 8.0f * s), (int)(by - 64.0f * s), 5.0f * s, { 220, 60, 60, 255 });
        DrawCircle((int)(fx - 8.0f * s), (int)(by - 64.0f * s), 2.0f * s, { 255, 240, 80, 255 });
        DrawCircle((int)(fx + 8.0f * s), (int)(by - 64.0f * s), 2.0f * s, { 255, 240, 80, 255 });

        DrawTriangle({ fx - 8.0f * s, by - 84.0f * s }, { fx + 8.0f * s, by - 84.0f * s }, { fx, by - 94.0f * s }, { 255, 200, 60, 255 });
    } else {
        Color bodyCol = e.rankColor();
        DrawRectangle((int)(fx - 16.0f * s), (int)(by - 36.0f * s), (int)(32.0f * s), (int)(42.0f * s), bodyCol);
        DrawRectangleLinesEx({ fx - 16.0f * s, by - 36.0f * s, 32.0f * s, 42.0f * s }, 2.0f, { 30, 20, 25, 255 });
        DrawRectangle((int)(fx - 14.0f * s), (int)(by + 6.0f * s),  (int)(12.0f * s), (int)(18.0f * s), bodyCol);
        DrawRectangle((int)(fx + 2.0f * s),  (int)(by + 6.0f * s),  (int)(12.0f * s), (int)(18.0f * s), bodyCol);

        DrawCircle((int)fx, (int)(by - 52.0f * s), 18.0f * s, bodyCol);
        DrawTriangle({ fx - 10.0f * s, by - 42.0f * s }, { fx - 6.0f * s,  by - 42.0f * s }, { fx - 9.0f * s, by - 48.0f * s }, WHITE);
        DrawTriangle({ fx + 6.0f * s,  by - 42.0f * s }, { fx + 10.0f * s, by - 42.0f * s }, { fx + 9.0f * s, by - 48.0f * s }, WHITE);
        DrawCircle((int)(fx - 6.0f * s), (int)(by - 52.0f * s), 4.0f * s, { 220, 60, 60, 255 });
        DrawCircle((int)(fx + 6.0f * s), (int)(by - 52.0f * s), 4.0f * s, { 220, 60, 60, 255 });
        DrawCircle((int)(fx - 6.0f * s), (int)(by - 52.0f * s), 2.0f * s, { 255, 240, 80, 255 });
        DrawCircle((int)(fx + 6.0f * s), (int)(by - 52.0f * s), 2.0f * s, { 255, 240, 80, 255 });
    }

    if (hitFlash) {
        DrawCircle((int)fx, (int)(by - 26.0f * s), 38.0f * s, { 255, 255, 235, 165 });
        DrawCircleLines((int)fx, (int)(by - 26.0f * s), 42.0f * s, { 255, 255, 255, 230 });
    }
}
