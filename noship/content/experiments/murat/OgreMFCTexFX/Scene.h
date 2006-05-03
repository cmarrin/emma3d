#pragma once

//
// This is a simple class for rendering robots in Ogre
//

class CScene : public Ogre::FrameListener
{
public:
    CScene(void);
    ~CScene(void);

    void CreateScene(Ogre::SceneManager *pSceneManager);

    virtual bool frameStarted(const Ogre::FrameEvent& evt);

private:    
};
