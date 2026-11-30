#include "App.h"
#include <string>

// 먼저 그릴 대상부터 순서대로 적습니다. 같은 줄에 그림이 몰리면 뒤쪽 대상은 숨겨질 수 있습니다.
static const int SPRITE_ORDER[12][12] = {
    { 1, 0, 3, 2, 5, 4, 7, 6, 9, 8, 11, 10 },
    { 10, 11, 8, 9, 6, 7, 4, 5, 2, 3, 0, 1 },
    { 2, 1, 4, 3, 0, 5, 8, 7, 10, 9, 6, 11 },
    { 11, 6, 9, 10, 7, 8, 5, 0, 3, 4, 1, 2 },
    { 3, 2, 5, 4, 1, 0, 9, 8, 11, 10, 7, 6 },
    { 6, 7, 10, 11, 8, 9, 0, 1, 4, 5, 2, 3 },
    { 4, 3, 0, 5, 2, 1, 10, 9, 6, 11, 8, 7 },
    { 7, 8, 11, 6, 9, 10, 1, 2, 5, 0, 3, 4 },
    { 5, 4, 1, 0, 3, 2, 11, 10, 7, 6, 9, 8 },
    { 8, 9, 6, 7, 10, 11, 2, 3, 0, 1, 4, 5 },
    { 0, 5, 2, 1, 4, 3, 6, 11, 8, 7, 10, 9 },
    { 9, 10, 7, 8, 11, 6, 3, 4, 1, 2, 5, 0 },
};

// 배경부터 그린 뒤 보스와 적, 탄, 플레이어를 차례로 그립니다.
// 겹쳐 보이는 순서도 원작과 같도록 맞춥니다.
void CApp::Render()
{
    m_renderer.BeginDraw(D3DCOLOR_XRGB(0, 5, 0));
    if (m_guideVisible)
    {
        DrawKeyGuide();
        m_renderer.EndDraw();
        return;
    }
    if (m_state == STATE_ENDING)
    {
        DrawEnding();
        m_renderer.EndDraw();
        return;
    }
    if (m_state == STATE_INTRO && !(m_returningFromDemo && m_screenTick == 0))
    {
        if (m_returningFromGameOver && m_screenTick == 0)
        {
            DrawHud();
            m_renderer.DrawTexture(m_gameOver.GetTexture(), 88, 72, 80, 8, 0, 0, 1, 1);
        }
        else
        {
            float frameV = (float)SCREEN_HEIGHT / m_intro.GetHeight();
            m_renderer.DrawTexture(m_intro.GetTexture(), 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, m_introStep * frameV, 1, (m_introStep + 1) * frameV);
        }
        m_renderer.EndDraw();
        return;
    }
    if (m_state == STATE_TITLE || m_state == STATE_START || (m_state == STATE_DEMO && !m_demoStarted))
    {
        DrawTitle();
        m_renderer.EndDraw();
        return;
    }
    if (m_state == STATE_READY)
    {
        DrawHud();
        m_renderer.DrawTexture(m_stageStart.GetTexture(), 96, 72, 64, 8, 0, 0, 1, 1);
        DrawHudNumber(GetStageNumber(), 19, 2, 72);
        m_renderer.EndDraw();
        return;
    }
    // 정해진 시간이 지날 때마다 배경을 한 칸씩 내립니다.
    if (m_state == STATE_GAME_OVER)
    {
        DrawHud();
        m_renderer.DrawTexture(m_gameOver.GetTexture(), 88, 72, 80, 8, 0, 0, 1, 1);
        m_renderer.EndDraw();
        return;
    }
    int top = (START_MAP_ROW - (int)m_scrollRows) * TILE_SIZE;
    float imageHeight = (float)m_stageBackground[m_stage].GetHeight();
    bool bossRoom = m_bossStarted && m_scrollRows >= 216;
    const int bossColors[] = {
        m_firstBoss.GetBackground(), m_secondBoss.GetBackground(), m_thirdBoss.GetBackground(), m_fourthBoss.GetBackground(),
        m_fifthBoss.GetBackground(), m_sixthBoss.GetBackground(), m_seventhBoss.GetBackground(), m_eighthBoss.GetBackground()
    };
    D3DCOLOR bossBackground = bossColors[m_stage] == 14 ? D3DCOLOR_XRGB(202, 211, 201) : D3DCOLOR_XRGB(0, 5, 0);
    if (bossRoom)
    {
        m_renderer.DrawQuad(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, bossBackground);
        CTexture* rooms[] = {
            m_firstBoss.IsRoomReady() ? &m_firstBossRoom : &m_firstBossEntry,
            &m_secondBossRoom, &m_thirdBossRoom, &m_fourthBossRoom,
            m_fifthBoss.IsRoomReady() ? &m_fifthBossRoom : &m_fifthBossEntry,
            m_sixthBoss.IsRoomReady() ? &m_sixthBossRoom : &m_sixthBossEntry,
            &m_seventhBossRoom,
            m_eighthBoss.IsRoomReady() ? &m_eighthBossRoom : &m_eighthBossEntry
        };
        CTexture& room = *rooms[m_stage];
        if (m_bossEntryScrolled && ((m_stage == 7 && !m_eighthBoss.IsRoomReady()) || (m_stage == 4 && !m_fifthBoss.IsRoomReady()) || (m_stage == 5 && !m_sixthBoss.IsRoomReady())))
        {
            m_renderer.DrawTexture(m_stageBackground[m_stage].GetTexture(), 0, 0, SCREEN_WIDTH, PLAYFIELD_HEIGHT, 0, top / imageHeight, 1, (top + PLAYFIELD_HEIGHT) / imageHeight);
        }
        else
        {
            m_renderer.DrawTexture(room.GetTexture(), 0, 0, SCREEN_WIDTH, PLAYFIELD_HEIGHT, 0, 0, 1, 1);
        }
    }
    else
    {
        m_renderer.DrawTexture(m_stageBackground[m_stage].GetTexture(), 0, 0, SCREEN_WIDTH, PLAYFIELD_HEIGHT, 0, top / imageHeight, 1, (top + PLAYFIELD_HEIGHT) / imageHeight);
    }

    if ((m_stageClock & 1) != 0)
    {
        DrawMapObjects();
    }
    DrawHud();
    if (m_ammoDisplay >= 0)
    {
        m_renderer.DrawQuad(32, 8, 16, 8, bossRoom ? bossBackground : D3DCOLOR_XRGB(0, 5, 0));
        DrawHudNumber(m_ammoDisplay, 5, 2, 8);
    }
    if (m_freezeDisplay >= 0)
    {
        m_renderer.DrawQuad(192, 8, 40, 8, D3DCOLOR_XRGB(0, 5, 0));
        DrawHudNumber(m_freezeDisplay / 60, 25, 2, 8);
        m_renderer.DrawTexture(m_timerColon.GetTexture(), 208, 8, 8, 8, 0, 0, 1, 1);
        DrawHudNumber(m_freezeDisplay % 60, 28, 2, 8);
    }
    if ((m_stageClock & 1) == 0)
    {
        DrawMapObjects();
    }
    if (m_stage == 0 && bossRoom && m_firstBoss.HasBody())
    {
        int x = m_firstBoss.GetDrawX();
        int y = m_firstBoss.GetDrawY();
        int frame = m_firstBoss.GetDrawFrame();
        m_renderer.DrawQuad((float)x, (float)y, 40, 40, bossBackground);
        m_renderer.DrawTexture(m_firstBossBody.GetTexture(), (float)x, (float)y, 40, 40, frame * 0.5f, 0, (frame + 1) * 0.5f, 1);
    }
    if (m_stage == 7 && bossRoom && m_eighthBoss.HasBody())
    {
        int x = m_eighthBoss.GetDrawX(), y = m_eighthBoss.GetDrawY();
        int frame = m_eighthBoss.GetDrawFrame();
        m_renderer.DrawQuad((float)x, (float)y, 48, 48, bossBackground);
        m_renderer.DrawTexture(m_eighthBossBody.GetTexture(), (float)x, (float)y, 48, 48, frame * 0.5f, 0, (frame + 1) * 0.5f, 1);
    }
    if (m_stage == 4 && bossRoom && m_fifthBoss.HasBody())
    {
        int x = m_fifthBoss.GetDrawX(), y = m_fifthBoss.GetDrawY();
        int frame = m_fifthBoss.GetDrawFrame();
        m_renderer.DrawQuad((float)x, (float)y, 40, 48, bossBackground);
        m_renderer.DrawTexture(m_fifthBossBody.GetTexture(), (float)x, (float)y, 40, 48, frame * 0.5f, 0, (frame + 1) * 0.5f, 1);
        if (m_fifthBoss.HasLaser())
        {
            m_renderer.DrawQuad((float)x + 8, (float)y + 8, 24, 24, bossBackground);
            m_renderer.DrawTexture(m_fifthBossLaser.GetTexture(), (float)x + 8, (float)y + 8, 24, 24, 0, 0, 1, 1);
        }
    }
    if (m_stage == 5 && bossRoom)
    {
        if (m_sixthBoss.HasBody())
        {
            int x = m_sixthBoss.GetDrawX(), y = m_sixthBoss.GetDrawY();
            int frame = m_sixthBoss.GetDrawFrame();
            m_renderer.DrawQuad((float)x, (float)y, 40, 48, bossBackground);
            m_renderer.DrawTexture(m_sixthBossBody.GetTexture(), (float)x, (float)y, 40, 48, frame * 0.5f, 0, (frame + 1) * 0.5f, 1);
        }
        int rows = m_sixthBoss.GetTongueRows();
        if (rows > 0)
        {
            int x = m_sixthBoss.GetTongueX(), height = rows < 12 ? rows * 8 : 96;
            m_renderer.DrawQuad((float)x, 80, 16, (float)height, bossBackground);
            m_renderer.DrawTexture(m_sixthBossTongue.GetTexture(), (float)x, 80, 16, (float)height, (rows - 1) / 16.0f, 0, rows / 16.0f, height / 96.0f);
        }
    }
    for (unsigned int& count : m_spriteRows)
    {
        count = 0;
    }
    bool unused[16] = {};
    if (m_player.IsExiting() && m_player.GetExitStep() > 0)
    {
        // 퇴장 중에는 원작의 보이지 않는 이미지 조각도 겹침 개수에 포함합니다.
        for (int i = 0; i < 8; ++i)
        {
            ReserveSprite(i < 4 ? -3 : 6, unused);
        }
    }
    if (m_playerVisible)
    {
        int y = m_player.GetDrawY() + 1 + m_player.GetDrawOffset();
        int death = m_player.GetDeathTick();
        if (!m_player.IsDead() || death < 64)
        {
            ReserveSprite(y - 10, unused);
            ReserveSprite(y, unused);
            ReserveSprite(y + 7, unused);
            if (m_player.GetDrawPowerMode() == 1)
            {
                ReserveSprite(y - 18, unused);
            }
        }
        else
        {
            y = m_player.GetY() + 1 + m_player.GetYOffset();
            if (death < 96)
            {
                ReserveSprite(y, unused);
            }
            if (death < 104)
            {
                ReserveSprite(y, unused);
            }
            ReserveSprite(y + 16, unused);
        }
    }
    bool arrowRows[3][16] = {};
    for (int i = 0; i < 3; ++i)
    {
        if (m_arrows[i].IsVisible())
        {
            ReserveSprite(m_arrows[i].GetDrawY() + 1, arrowRows[i]);
        }
    }
    if (m_bossStarted)
    {
        if (m_stage == 0)
        {
            DrawFirstBossSprites();
        }
        else
        {
            CTexture* sheets[] = {
                &m_secondBossSprites, &m_thirdBossSprites, &m_fourthBossSprites,
                &m_fifthBossSprites, &m_sixthBossSprites, &m_seventhBossSprites, &m_eighthBossSprites
            };
            DrawSpriteBoss(*sheets[m_stage - 1]);
        }
    }
    else
    {
        DrawEnemies();
    }

    // 화살을 먼저 그리고 그 위에 플레이어를 그립니다.
    for (int i = 2; i >= 0; --i)
    {
        const CArrow& arrow = m_arrows[i];
        if (arrow.IsVisible())
        {
            DrawSpriteRows(m_weaponSheet, arrow.GetDrawX(), arrow.GetDrawY() + 1, arrow.GetPicture() * 16, 0, arrowRows[i]);
        }
    }

    if (!m_playerVisible || m_player.IsDeathFinished())
    {
        m_renderer.EndDraw();
        return;
    }
    // 이동 방향이 바뀌어도 원작처럼 위를 보는 모습을 유지합니다.
    // 그림자를 먼저 그린 뒤 캐릭터를 겹쳐 그립니다.
    float x = (float)m_player.GetDrawX();
    float y = (float)(m_player.GetDrawY() + 1 - 10 + m_player.GetDrawOffset());
    float u1 = m_player.GetDrawFrame() * 16.0f / m_playerBody.GetWidth();
    float u2 = (m_player.GetDrawFrame() + 1) * 16.0f / m_playerBody.GetWidth();
    int powerPicture = m_player.GetPowerPicture(m_tick + m_clockOffset);
    if (powerPicture >= 0 && (!m_player.IsDead() || m_player.GetDeathTick() < 64))
    {
        float py = (float)(m_player.GetDrawY() - 20 + m_player.GetDrawOffset());
        int skip = m_player.IsExiting() && m_player.GetExitStep() > 0 && py < 22 ? 22 - (int)py : 0;
        if (skip < 48)
        {
            int frame = powerPicture * 2 + m_player.GetDrawFrame();
            float u = 24.0f / m_powerPlayerSheet.GetWidth();
            m_renderer.DrawTexture(m_powerPlayerSheet.GetTexture(), x - 4, py + skip, 24, (float)(48 - skip), frame * u, skip / 48.0f, (frame + 1) * u, 1);
        }
    }
    else if (!m_player.IsDead() || m_player.GetDeathTick() < 64)
    {
        CTexture& body = m_player.IsDead() && m_player.GetDeathTick() > 0 && m_player.GetDeathFrame() == 0 ? m_playerFlash : m_playerBody;
        int skip = m_player.IsExiting() && m_player.GetExitStep() > 0 && y < 22 ? 22 - (int)y : 0;
        if (skip < 33)
        {
            float v = skip / 33.0f;
            m_renderer.DrawTexture(m_playerShadow.GetTexture(), x, y + skip, 16, (float)(33 - skip), u1, v, u2, 1);
            m_renderer.DrawTexture(body.GetTexture(), x, y + skip, 16, (float)(33 - skip), u1, v, u2, 1);
        }
    }
    else
    {
        int frame = m_player.GetDeathFrame();
        float frameU = 16.0f / m_playerDeath.GetWidth();
        m_renderer.DrawTexture(m_playerDeath.GetTexture(), (float)m_player.GetX(), (float)(m_player.GetY() + 1 + m_player.GetYOffset()), 16, 16, frame * frameU, 0, (frame + 1) * frameU, 1);
    }

    m_renderer.EndDraw();
}

// 적의 몸과 그림자를 나눠 그립니다.
// 같은 가로줄에 너무 많은 이미지가 겹치면 원작처럼 일부를 숨깁니다.
void CApp::DrawEnemies()
{
    // 몸과 그림자를 놓을 위치와 겹쳐 그릴 순서입니다.
    static const int OFFSET[35][4] = {
        { 0, 0, 0, 0 },
        { -3, -4, -8, -8 },
        { 0, -4, -8, -6 },
        { -8, -4, 0, 0 },
        { 0, 0, -8, -8 },
        { -8, -8, 12, -8 },
        { -8, -8, 12, -8 },
        { -8, -8, -4, -5 },
        { -8, -8, -5, -4 },
        { -8, -8, 14, -8 },
        { -8, -8, -8, -8 },
        { -7, -8, -7, -8 },
        { -8, -8, -8, -8 },
        { -7, -8, -7, -8 },
        { -16, -16, -16, 0 },
        { -16, -24, -16, 8 },
        { -8, -32, -8, 16 },
        { -8, -8, 14, -8 },
        { -8, -8, 14, -8 },
        { -8, -8, 10, -8 },
        { -8, -8, 9, -8 },
        { -8, -8, 9, -8 },
        { -8, -8, 9, -8 },
        { -8, -8, -5, -4 },
        { -8, -8, -5, -12 },
        { -8, -8, -6, -4 },
        { -8, -8, -6, -12 },
        { -8, -8, -2, -4 },
        { -7, -8, -1, -12 },
        { -8, -8, -8, -8 },
        { -7, -8, -7, -8 },
        { -8, -8, -8, -8 },
        { -7, -8, -7, -8 },
        { -8, -8, -6, -4 },
        { -8, -8, -6, -12 },
    };

    CTexture* enemySheets[16][2] = {
        {&m_ambushEnemyLayers, &m_ambushEnemyLayers},
        {&m_curveEnemyBody, &m_curveEnemyShadow},
        {&m_swoopEnemyBody, &m_swoopEnemyShadow},
        {&m_riseEnemyBody, &m_riseEnemyShadow},
        {&m_chargeEnemyBody, &m_chargeEnemyShadow},
        {&m_maskEnemyLayers, &m_maskEnemyLayers},
        {&m_largeEnemyLayers, &m_largeEnemyLayers},
        {&m_armoredEnemyLayers, &m_armoredEnemyLayers},
        {&m_sideEnemyBody, &m_sideEnemyShadow},
        {&m_heavyEnemyLayers, &m_heavyEnemyLayers},
        {&m_turnEnemyBody, &m_turnEnemyShadow},
        {&m_aimEnemyBody, &m_aimEnemyShadow},
        {&m_orbEnemyBody, &m_orbEnemyShadow},
        {&m_ghostEnemyLayers, &m_ghostEnemyLayers},
        {&m_basicEnemyLayers, &m_basicEnemyLayers},
        {&m_splitEnemyLayers, &m_splitEnemyLayers}
    };
    int picture[7] = {};
    bool rows[7][2][16] = {};
    bool bulletRows[8][16] = {};
    bool crystalRows[2][16] = {};
    for (int i = 0; i < 7; ++i)
    {
        const CEnemy& enemy = m_enemyPictures[i];
        static const int BASE_FRAME[] = {22, 5, 5, 5, 17, 25, 27, 12, 9, 10, 5, 19, 20, 33, 7, 29};
        int frame = BASE_FRAME[enemy.GetType()];
        if (enemy.GetType() != EnemyZigzag)
        {
            frame += enemy.GetFrame() - 5;
        }
        if (enemy.IsDead() && enemy.GetDeathStep() > 0)
        {
            frame = 4;
            if (!enemy.IsBonus())
            {
                int phase = (enemy.GetDeathStep() - 1) / 6;
                frame = phase + 1 + (((enemy.GetDrawTick() + m_clockOffset) & 2) != 0);
                if (frame == 4)
                {
                    frame = 0;
                }
            }
        }
        if ((enemy.GetType() == EnemyHide || enemy.GetType() == EnemySplit) && enemy.GetFrame() == 0 && (!enemy.IsDead() || enemy.GetDeathStep() == 0))
        {
            frame = 0;
        }
        picture[i] = frame;
    }
    for (int position = 0; position < 12; ++position)
    {
        int i = SPRITE_ORDER[m_spriteTurn][position];
        if (i == 11)
        {
            for (int layer = 0; layer < 2; ++layer)
            {
                int y = (m_powerPictures[layer].y + 1) & 255;
                if (y > 224)
                {
                    y -= 256;
                }
                ReserveSprite(y, crystalRows[layer]);
            }
            continue;
        }
        if (i >= 7)
        {
            if (i < 11)
            {
                for (int layer = 0; layer < 2; ++layer)
                {
                    int index = (i - 7) * 2 + layer;
                    if (m_bulletPictures[index].IsActive())
                    {
                        ReserveSprite(m_bulletPictures[index].GetDrawY(), bulletRows[index]);
                    }
                }
            }
            continue;
        }
        if (!m_enemyPictures[i].IsActive())
        {
            continue;
        }
        for (int layer = 0; layer < 2; ++layer)
        {
            ReserveSprite(m_enemyPictures[i].GetY() + 1 + OFFSET[picture[i]][layer * 2], rows[i][layer]);
        }
    }
    for (int position = 11; position >= 0; --position)
    {
        int i = SPRITE_ORDER[m_spriteTurn][position];
        if (i == 11)
        {
            for (int layer = 1; layer >= 0; --layer)
            {
                const auto& sprite = m_powerPictures[layer];
                if (sprite.color == 0)
                {
                    continue;
                }
                int y = (sprite.y + 1) & 255;
                if (y > 224)
                {
                    y -= 256;
                }
                int frame;
                if (layer == 0)
                {
                    if (sprite.color == 15)
                    {
                        frame = 0;
                    }
                    else if (sprite.color == 1)
                    {
                        frame = 1;
                    }
                    else
                    {
                        frame = 2;
                    }
                }
                else if (sprite.color == 1)
                {
                    frame = 3;
                }
                else if (sprite.color == 5)
                {
                    frame = 4;
                }
                else if (sprite.color == 7)
                {
                    frame = 5;
                }
                else if (sprite.color == 15)
                {
                    frame = 6;
                }
                else
                {
                    frame = 7;
                }
                if (layer == 0 && sprite.pattern != 56)
                {
                    static const int PATTERNS[] = {148, 16, 24, 64, 28, 52, 20};
                    for (int p = 0; p < 7; ++p)
                    {
                        if (sprite.pattern == PATTERNS[p])
                        {
                            int colorFrame = 2;
                            if (sprite.color == 15)
                            {
                                colorFrame = 0;
                            }
                            else if (sprite.color == 1)
                            {
                                colorFrame = 1;
                            }
                            frame = 8 + p * 3 + colorFrame;
                        }
                    }
                }
                DrawSpriteRows(m_powerCrystalSheet, sprite.x, y, frame * 16, 0, crystalRows[layer]);
            }
            continue;
        }
        if (i >= 7)
        {
            if (i < 11)
            {
                for (int layer = 1; layer >= 0; --layer)
                {
                    int index = (i - 7) * 2 + layer;
                    const CEnemyBullet& bullet = m_bulletPictures[index];
                    if (bullet.IsActive())
                    {
                        CTexture* image = &m_enemyBulletBody;
                        switch (bullet.GetKind())
                        {
                        case 1:
                            image = &m_directionBulletBody;
                            break;
                        case 3:
                        case 7:
                            image = &m_slowEnemyBulletBody;
                            break;
                        case 4:
                        case 5:
                            image = &m_bossBulletBody;
                            break;
                        case 6:
                            image = &m_rotatingBullet;
                            break;
                        }
                        if (bullet.IsDying())
                        {
                            image = &m_bulletExit;
                        }
                        int frame;
                        if (bullet.IsDying() || bullet.GetKind() == 6)
                        {
                            frame = bullet.GetFrame();
                        }
                        else if (bullet.GetKind() == 1)
                        {
                            frame = bullet.GetDirection();
                        }
                        else
                        {
                            frame = 0;
                        }
                        DrawSpriteRows(*image, bullet.GetX(), bullet.GetDrawY(), frame * 16, 0, bulletRows[index]);
                    }
                }
            }
            continue;
        }
        const CEnemy& enemy = m_enemyPictures[i];
        if (!enemy.IsActive())
        {
            continue;
        }
        int frame = picture[i];
        for (int layer = 1; layer >= 0; --layer)
        {
            int dy = OFFSET[frame][layer * 2];
            int dx = OFFSET[frame][layer * 2 + 1];
            CTexture* image = enemySheets[enemy.GetType()][layer];
            if (frame < 5)
            {
                image = &m_enemyDeathBody;
            }
            else if (frame == 7 || frame == 8)
            {
                image = &m_basicEnemyLayers;
            }
            bool bat = frame >= 25 && (enemy.GetType() == EnemyCross || enemy.GetType() == EnemyHeavy || enemy.GetType() == EnemyHide || enemy.GetType() == EnemySplit);
            bool armored = frame >= 12 && enemy.GetType() == EnemyMask;
            bool ambush = frame >= 22 && enemy.GetType() == EnemyWait;
            int sourceFrame;
            if (frame < 5)
            {
                sourceFrame = frame;
            }
            else if (armored || ambush || bat)
            {
                sourceFrame = enemy.GetFrame() - 5;
            }
            else
            {
                sourceFrame = enemy.GetFrame();
            }
            int frameWidth = 24, anchorX = 8, anchorY = 8;
            if (bat)
            {
                frameWidth = 32;
                anchorX = 16;
            }
            else if (armored)
            {
                frameWidth = 64;
                anchorX = 32;
                anchorY = 16;
            }
            else if (ambush)
            {
                frameWidth = 28;
                anchorX = 12;
            }
            int px = sourceFrame * frameWidth + dx + anchorX;
            int py = dy + anchorY;
            bool layered = frame < 5 || enemy.GetType() == EnemySmall || enemy.GetType() == EnemyStop || armored || ambush || bat;
            if (layered)
            {
                py += layer * (image->GetHeight() / 2);
            }
            DrawSpriteRows(*image, enemy.GetX() + dx, enemy.GetY() + 1 + dy, px, py, rows[i][layer]);
        }
    }
}

// 1보스와 함께 나오는 작은 적, 탄을 원작의 순서대로 그립니다.
void CApp::DrawFirstBossSprites()
{
    bool rows[22][16] = {};
    CFirstBoss::Sprite sprites[22];
    for (int i = 0; i < 22; ++i)
    {
        sprites[i] = m_bossPictures[i];
    }
    bool pieces = m_firstBoss.GetState() >= 5 || m_firstBoss.IsFinished();
    if (!pieces)
    {
        for (int i = 0; i < 8; ++i)
        {
            const CEnemyBullet& bullet = m_bulletPictures[i];
            sprites[14 + i] = {bullet.GetX(), bullet.IsActive() ? bullet.GetY() & 255 : 224,
                0, bullet.IsActive() ? 15 : 0};
        }
    }
    for (int position = 0; position < 12; ++position)
    {
        int group = SPRITE_ORDER[m_spriteTurn][position];
        if (group >= 11)
        {
            continue;
        }
        for (int layer = 0; layer < 2; ++layer)
        {
            int i = group * 2 + layer;
            int y = (sprites[i].y + 1) & 255;
            if (y > 224)
            {
                y -= 256;
            }
            ReserveSprite(y, rows[i]);
        }
    }
    static const int PATTERN[] = {68, 72, 76, 80, 84, 192, 196, 200};
    for (int position = 11; position >= 0; --position)
    {
        int group = SPRITE_ORDER[m_spriteTurn][position];
        if (group >= 11)
        {
            continue;
        }
        for (int layer = 1; layer >= 0; --layer)
        {
            int i = group * 2 + layer;
            const CFirstBoss::Sprite& sprite = sprites[i];
            if ((sprite.color & 15) == 0)
            {
                continue;
            }
            int y = (sprite.y + 1) & 255;
            if (y > 224)
            {
                y -= 256;
            }
            if (!pieces && i >= 14)
            {
                const CEnemyBullet& bullet = m_bulletPictures[i - 14];
                CTexture* image = &m_enemyBulletBody;
                if (bullet.GetKind() == 8)
                {
                    image = &m_bossBulletBody;
                }
                else if (bullet.GetKind() == 1)
                {
                    image = &m_directionBulletBody;
                }
                else if (bullet.GetKind() == 3 || bullet.GetKind() == 7)
                {
                    image = &m_slowEnemyBulletBody;
                }
                DrawSpriteRows(*image, sprite.x, y, bullet.GetKind() == 1 ? bullet.GetDirection() * 16 : 0, 0, rows[i]);
            }
            else
            {
                for (int frame = 0; frame < 8; ++frame)
                {
                    if (PATTERN[frame] == sprite.pattern)
                    {
                        DrawSpriteRows(m_firstBossSprites, sprite.x, y, frame * 16, 0, rows[i]);
                        break;
                    }
                }
            }
        }
    }
}

// 보스와 탄을 작은 이미지 조각으로 나눠 겹쳐 그립니다.
// 먼저 나온 조각부터 표시할 수 있는 화면 줄을 확인합니다.
void CApp::DrawSpriteBoss(CTexture& sheet)
{
    bool rows[22][16] = {};
    CFirstBoss::Sprite sprites[22];
    for (int i = 0; i < 22; ++i)
    {
        sprites[i] = m_bossPictures[i];
    }
    if ((m_stage == 2 && m_thirdBoss.GetState() < 6 && !m_thirdBoss.IsFinished()) || (m_stage == 4 && m_fifthBoss.GetState() < 5 && !m_fifthBoss.IsFinished()) || (m_stage == 5 && m_sixthBoss.GetState() < 5 && !m_sixthBoss.IsFinished()) || (m_stage == 6 && m_seventhBoss.GetState() < 5 && !m_seventhBoss.IsFinished()) || (m_stage == 7 && m_eighthBoss.GetState() < 7 && !m_eighthBoss.IsFinished()))
    {
        static const int PATTERN[] = {0, 116, 88, 88, 96, 96, 100, 88, 96, 0, 132, 132, 144, 152, 152};
        static const int DIRECTION[] = {140, 136, 136, 12, 12, 128, 128, 124, 124, 120, 120, 116, 116, 144, 144, 140};
        for (int i = 0; i < 8; ++i)
        {
            const CEnemyBullet& bullet = m_bulletPictures[i];
            int pattern;
            if (bullet.GetKind() == 1)
            {
                pattern = DIRECTION[bullet.GetDirection()];
            }
            else if (bullet.GetKind() == 12)
            {
                static const int FRAMES[] = {168, 180, 176, 172};
                pattern = FRAMES[bullet.GetFrame()];
            }
            else
            {
                pattern = PATTERN[bullet.GetKind()];
            }
            sprites[14 + i] = {bullet.GetX(), bullet.IsActive() ? bullet.GetY() & 255 : 224, pattern, bullet.IsActive() ? 15 : 0};
        }
    }
    int order[22] = {}, count = 0;
    bool ended = false;
    for (int position = 0; position < 12 && !ended; ++position)
    {
        int group = SPRITE_ORDER[m_spriteTurn][position];
        if (group >= 11)
        {
            continue;
        }
        for (int layer = 0; layer < 2; ++layer)
        {
            int i = group * 2 + layer;
            if (sprites[i].y == 208)
            {
                ended = true;
                break;
            }
            order[count++] = i;
            int y = (sprites[i].y + 1) & 255;
            if (y > 224)
            {
                y -= 256;
            }
            ReserveSprite(y, rows[i]);
        }
    }
    for (int position = count - 1; position >= 0; --position)
    {
        int i = order[position];
        const CFirstBoss::Sprite& sprite = sprites[i];
        if ((sprite.color & 15) == 0)
        {
            continue;
        }
        int y = (sprite.y + 1) & 255;
        if (y > 224)
        {
            y -= 256;
        }
        DrawSpriteRows(sheet, sprite.x, y, (sprite.pattern & 252) * 4, (sprite.color & 15) * 16, rows[i]);
    }
}

void CApp::ReserveSprite(int y, bool allowed[16])
{
    // 원작 기기는 화면 한 줄에 이미지 조각을 네 개까지만 표시합니다.
    // 이미 네 개가 겹친 줄에서는 뒤에 나온 조각을 숨깁니다.
    for (int line = 0; line < 16; ++line)
    {
        int row = y + line;
        allowed[line] = row >= 0 && row < SCREEN_HEIGHT && m_spriteRows[row]++ < 4;
    }
}

void CApp::DrawSpriteRows(CTexture& image, int x, int y, int px, int py, const bool allowed[16])
{
    for (int line = 0; line < 16;)
    {
        if (!allowed[line])
        {
            ++line;
            continue;
        }
        int start = line;
        while (line < 16 && allowed[line])
        {
            ++line;
        }
        m_renderer.DrawTexture(image.GetTexture(), (float)x, (float)(y + start), 16, (float)(line - start), (float)px / image.GetWidth(), (float)(py + start) / image.GetHeight(), (float)(px + 16) / image.GetWidth(), (float)(py + line) / image.GetHeight());
    }
}

void CApp::DrawHud()
{
    CTexture& background = m_bossStarted && m_scrollRows >= 216 ? m_bossHud : m_hudBackground;
    m_renderer.DrawTexture(background.GetTexture(), 0, PLAYFIELD_HEIGHT, SCREEN_WIDTH, 16, 0, 0, 1, 1);
    DrawHudNumber(m_score, 7, 6);
    DrawHudNumber(m_highScore, 16, 6);
    // 현재 플레이 중인 캐릭터를 뺀 나머지 목숨 수를 표시합니다.
    bool demo = m_state == STATE_DEMO || (m_returningFromDemo && m_state == STATE_INTRO && m_screenTick == 0);
    int spareLives = 0;
    if (!demo && m_lives > 0)
    {
        spareLives = m_lives - 1;
    }
    DrawHudNumber(spareLives, 22, 2);
    DrawHudNumber(demo ? 0 : GetStageNumber(), 29, 2);
}

void CApp::DrawHudNumber(unsigned int value, int rightColumn, int columns, int y)
{
    CTexture& digits = m_state != STATE_READY && m_bossStarted && m_scrollRows >= 216 ? m_bossDigits : m_hudDigits;
    float digitU = (float)TILE_SIZE / digits.GetWidth();
    for (int column = 0; column < columns; ++column)
    {
        // 숫자는 적어도 두 자리로 표시하고 그 앞의 빈 공간은 그대로 둡니다.
        if (column >= 2 && value == 0)
        {
            break;
        }

        int digit = value % 10;
        value /= 10;
        m_renderer.DrawTexture(digits.GetTexture(), (float)((rightColumn - column) * TILE_SIZE), (float)y, TILE_SIZE, TILE_SIZE, digit * digitU, 0, (digit + 1) * digitU, 1);
    }
}

void CApp::DrawTitle()
{
    m_renderer.DrawTexture(m_title.GetTexture(), 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, 1, 1);
    if (m_state != STATE_START || m_screenTick < 2)
    {
        return;
    }

    m_renderer.DrawQuad(72, 128, 112, 8, D3DCOLOR_XRGB(0, 5, 0));
    // 원작과 같은 간격으로 시작 문구를 보였다 숨깁니다.
    if (m_screenTick >= 65 || ((65 - m_screenTick) & 4) == 0)
    {
        m_renderer.DrawTexture(m_playStart.GetTexture(), 72, 128, 112, 8, 0, 0, 1, 1);
    }
}

void CApp::DrawMapObjects()
{
    for (const MapObject& object : m_mapObjects)
    {
        if ((!object.active && object.picture != PictureExit) || object.picture == PictureHidden)
        {
            continue;
        }
        if (object.picture == PictureBridge)
        {
            if (object.y < 16)
            {
                continue;
            }
            int y = (object.y - 16) & ~7;
            int height = y + 32 > PLAYFIELD_HEIGHT ? PLAYFIELD_HEIGHT - y : 32;
            m_renderer.DrawTexture(m_mapBridge.GetTexture(), (float)((object.x - 9) & ~7), (float)y, 32, (float)height, m_stage / 8.0f, 0, (m_stage + 1) / 8.0f, height / 32.0f);
            continue;
        }
        CTexture* image = &m_mapCollected;
        if (object.picture == PictureQuestion)
        {
            image = &m_mapQuestion;
        }
        else if (object.picture == PictureReward)
        {
            switch (object.kind)
            {
            case MapLife:
                image = &m_mapLife;
                break;
            case MapBomb:
                image = &m_mapBomb;
                break;
            case MapFreeze:
                image = &m_mapFreeze;
                break;
            default:
                image = &m_mapScore;
                break;
            }
        }
        else if (object.picture == PictureWall)
        {
            image = &m_mapSolid;
        }
        else if (object.picture == PictureExit)
        {
            image = &m_mapExit;
        }
        float x = (float)(object.x & ~7);
        float y = (float)(object.y & ~7);
        int height = (int)y + 16 > PLAYFIELD_HEIGHT ? PLAYFIELD_HEIGHT - (int)y : 16;
        if (height <= 0)
        {
            continue;
        }
        m_renderer.DrawQuad(x, y, 16, (float)height, D3DCOLOR_XRGB(0, 5, 0));
        m_renderer.DrawTexture(image->GetTexture(), x, y, 16, (float)height, 0, 0, 1, height / 16.0f);
    }
}

// 구출 장면에서 인물과 안내 화면을 차례로 그립니다.
void CApp::DrawEnding()
{
    int step = m_ending.GetStep();
    if (step == 1)
    {
        m_renderer.DrawTexture(m_endingMessage.GetTexture(), 0, 0, 256, 192, 0, 0, 1, 1);
        return;
    }
    CTexture& room = m_endingRoom;
    m_renderer.DrawTexture(room.GetTexture(), 0, 0, 256, 176, 0, 0, 1, 1);
    DrawHud();
    if (step == 0)
    {
        if (m_ammoDisplay >= 0)
        {
            m_renderer.DrawQuad(32, 8, 16, 8, D3DCOLOR_XRGB(0, 5, 0));
            DrawHudNumber(m_ammoDisplay, 5, 2, 8);
        }
        m_renderer.DrawQuad(168, 184, 16, 8, D3DCOLOR_XRGB(0, 5, 0));
        m_renderer.DrawQuad(224, 184, 16, 8, D3DCOLOR_XRGB(0, 5, 0));
        DrawHudNumber(m_endingLives - 1, 22, 2);
        DrawHudNumber(m_endingStage, 29, 2);
        return;
    }
    int wipe = m_ending.GetWipe();
    if (wipe > 0)
    {
        int x = wipe * 8, y = (wipe > 5 ? wipe - 5 : 0) * 8;
        m_renderer.DrawQuad(0, 0, (float)x, 176, D3DCOLOR_XRGB(0, 5, 0));
        m_renderer.DrawQuad((float)(256 - x), 0, (float)x, 176, D3DCOLOR_XRGB(0, 5, 0));
        m_renderer.DrawQuad((float)x, 0, (float)(256 - 2 * x), (float)y, D3DCOLOR_XRGB(0, 5, 0));
        m_renderer.DrawQuad((float)x, (float)(176 - y), (float)(256 - 2 * x), (float)y, D3DCOLOR_XRGB(0, 5, 0));
    }
    if (step >= 6)
    {
        m_renderer.DrawTexture(m_endingLove.GetTexture(), 0, 0, 256, 176, 0, 0, 1, 1);
    }
    if (!m_ending.HasSprites())
    {
        return;
    }
    for (unsigned int& count : m_spriteRows)
    {
        count = 0;
    }
    bool unused[16] = {};
    for (int i = 0; i < 8; ++i)
    {
        ReserveSprite(i < 4 ? -3 : 6, unused);
    }
    int heroY = m_ending.GetHeroY() + 1 + m_ending.GetHeroOffset();
    ReserveSprite(heroY - 10, unused);
    ReserveSprite(heroY, unused);
    ReserveSprite(heroY + 7, unused);
    const int OFFSET[4][2] = {{-5, 3}, {-8, 0}, {6, 1}, {9, 4}};
    bool rows[4][16] = {};
    int y[4];
    for (int i = 0; i < 4; ++i)
    {
        y[i] = ((m_ending.GetPrincessY() + OFFSET[i][0]) & 255) + 1;
        if (y[i] > 224)
        {
            y[i] -= 256;
        }
        ReserveSprite(y[i], rows[i]);
    }
    for (int i = 3; i >= 0; --i)
    {
        DrawSpriteRows(m_princess, 120 + OFFSET[i][1], y[i], i * 16, 0, rows[i]);
    }
    float frame = m_ending.GetHeroFrame() * 0.5f;
    m_renderer.DrawTexture(m_playerShadow.GetTexture(), (float)m_ending.GetHeroX(), (float)(heroY - 10), 16, 33, frame, 0, frame + 0.5f, 1);
    m_renderer.DrawTexture(m_playerBody.GetTexture(), (float)m_ending.GetHeroX(), (float)(heroY - 10), 16, 33, frame, 0, frame + 0.5f, 1);
}

void CApp::DrawGuideText(const char* text, int x, int y)
{
    float u = 8.0f / m_guideFont.GetWidth();
    for (; *text; ++text, x += TILE_SIZE)
    {
        if (*text > ' ' && *text <= '_')
        {
            int glyph = *text - ' ';
            m_renderer.DrawTexture(m_guideFont.GetTexture(), (float)x, (float)y, TILE_SIZE, TILE_SIZE, glyph * u, 0, (glyph + 1) * u, 1);
        }
    }
}

void CApp::DrawKeyGuide()
{
    m_renderer.DrawQuad(16, 24, 224, 144, D3DCOLOR_XRGB(202, 211, 201));
    m_renderer.DrawQuad(17, 25, 222, 142, D3DCOLOR_XRGB(0, 5, 0));
    DrawGuideText("KEY GUIDE", 88, 32);
    DrawGuideText("1 TO 8       STAGE", 32, 56);
    DrawGuideText("SHIFT 1 TO 8 BOSS", 32, 72);
    DrawGuideText("F5           RESTART", 32, 88);
    DrawGuideText("F6           GOD MODE", 32, 104);
    DrawGuideText(m_player.IsInvincible() ? "GOD MODE ON" : "GOD MODE OFF", 80, 120);
    DrawGuideText("Q CLOSE     GAME PAUSED", 32, 144);
}
