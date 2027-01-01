#ifndef MANPARTS_H
#define MANPARTS_H

/* The joints of a man, the numbers for getParts. The player, most enemies and the people all have the same ones; what comes
   after them is different in each model. R and L are the sides of the man himself, as in the names of the meshes ("RH_00");
   a mirrored motion exchanges them. GUESS: the names */
enum eManParts {
    MAN_ROOT = 0,
    MAN_BELLY = 1,
    MAN_CHEST = 2,
    MAN_NECK = 3,
    MAN_HEAD = 4,
    MAN_COLLAR_R = 5,
    MAN_COLLAR_R_2 = 6, /* between the collar and the shoulder */
    MAN_SHOULDER_R = 7,
    MAN_ELBOW_R = 8,
    MAN_FOREARM_R = 9,
    MAN_HAND_R = 10,
    MAN_COLLAR_L = 11,
    MAN_COLLAR_L_2 = 12,
    MAN_SHOULDER_L = 13,
    MAN_ELBOW_L = 14,
    MAN_FOREARM_L = 15,
    MAN_HAND_L = 16,
    MAN_WAIST = 17, /* where the legs begin */
    MAN_HIP_R = 18,
    MAN_KNEE_R = 19,
    MAN_FOOT_R = 20,
    MAN_TOE_R = 21,
    MAN_HIP_L = 22,
    MAN_KNEE_L = 23,
    MAN_FOOT_L = 24,
    MAN_TOE_L = 25,
    MAN_HEAD_2 = 26,       /* at the same place as the head */
    MAN_CAMERA_EYE = 27,   /* these two are no joints: a motion moves the camera with them, cPartsCamera::SetParts */
    MAN_CAMERA_TARGET = 28,
    MAN_BUST = 29          /* only the women */
};

#endif
