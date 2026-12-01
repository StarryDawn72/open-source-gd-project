#pragma once

#include "cocos2d.h"

class GJGroundLayer : public cocos2d::CCLayer {
public:
    virtual void showGround();
    virtual void fadeOutGround(float duration);

    void fadeInFinished();

    virtual void draw() {}
    virtual void fadeInGround(float duration);
    
    void toggleVisible01(bool visible);
    void toggleVisible02(bool visible);

    void loadGroundSprites(int count, bool floor);
    void updateGroundPos(cocos2d::CCPoint pos);
    void updateGround01Color(cocos2d::ccColor3B color);
    void updateGround02Color(cocos2d::ccColor3B color);
    void createLine(int lineType);

    virtual bool init(int groundID, int lineType);
    GJGroundLayer* create(int groundID, int lineType);

    void updateGroundWidth(bool scaled);
    void updateLineBlend(bool blend);
    void hideShadows();
    void updateShadows();
    float scaleGround(float scale);
    void updateShadowXPos(float leftX, float rightX);
    void deactivateGround();
    void positionGround(float y);
    float getGroundY();


    cocos2d::CCSprite* m_ground1Sprite = NULL;
    cocos2d::CCSprite* m_ground2Sprite = NULL;
    float m_textureWidth = 0.0f;
    cocos2d::CCSprite* m_lineSprite = NULL;

    bool m_showGround = false;
    bool m_blendLine = false;
    float m_ground1Offset;
    int m_lineType = 0;
    float m_groundWidth = 0.0f;

    bool m_showGround1 = true;
    bool m_showGround2 = true;

    float m_unk1cc = 0.0f; // Unused. Name from Geode bindings
    bool m_cameraRotated = false;    
};