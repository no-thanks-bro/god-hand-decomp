/* The models that are not shown because they stand between the camera and the player. */
#ifndef HIDEMODELMGR_H
#define HIDEMODELMGR_H

class HideModelMgr {
public:
    void roomInit();
    void ResetHiddenModels();
    void ClearHiddenModelList();

    static HideModelMgr g_Singleton;
};

#endif
