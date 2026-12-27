// Ghost Guess: the camera, which moves in a straight line to a new place.

#include "GhostGuess.h"

// Puts the camera at its start.
void ghostGuess_CameraInit(void) {
    ghostGuess_CameraTimeLeft = ghostGuess_CameraTimeMax = 0;
    CZoom = 300.0f;
    CRot.x = -10.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 100.0f;
    Center.z = 0.0f;
    ghostGuess_ZoomStart = 300.0f;
    ghostGuess_RotStart.x = -10.0f;
    ghostGuess_RotStart.y = 0.0f;
    ghostGuess_RotStart.z = 0.0f;
    ghostGuess_CenterStart.x = ghostGuess_CenterStart.z = CRot.y;
    ghostGuess_CenterStart.y = 100.0f;
}

// Starts a move of the camera to these values.
void ghostGuess_CameraMoveStart(f32 zoom, f32 x, f32 y, f32 z, f32 rotX, f32 rotY, f32 rotZ, u16 time) {
    ghostGuess_ZoomEnd = zoom;
    ghostGuess_CenterEnd.x = x;
    ghostGuess_CenterEnd.y = y;
    ghostGuess_CenterEnd.z = z;
    ghostGuess_RotEnd.x = rotX;
    ghostGuess_RotEnd.y = rotY;
    ghostGuess_RotEnd.z = rotZ;
    if (ghostGuess_CameraTimeLeft == 0) {
        ghostGuess_CameraTimeMax = time;
        ghostGuess_CameraTimeLeft = time;
    }
}

// The place that was reached is the start of the next move.
void ghostGuess_CameraMoveEnd(void) {
    ghostGuess_ZoomStart = ghostGuess_ZoomEnd;
    ghostGuess_RotStart.x = ghostGuess_RotEnd.x;
    ghostGuess_RotStart.y = ghostGuess_RotEnd.y;
    ghostGuess_RotStart.z = ghostGuess_RotEnd.z;
    ghostGuess_CenterStart.x = ghostGuess_CenterEnd.x;
    ghostGuess_CenterStart.y = ghostGuess_CenterEnd.y;
    ghostGuess_CenterStart.z = ghostGuess_CenterEnd.z;
}

// Moves the camera from the old to the new values.
void ghostGuess_CameraMain(omObjData *obj) {
    f32 rate;

    if (ghostGuess_CameraTimeLeft != 0) {
        if (--ghostGuess_CameraTimeLeft == 0) {
            ghostGuess_CameraMoveEnd();
        }
        rate = (f32)(ghostGuess_CameraTimeMax - ghostGuess_CameraTimeLeft) / ghostGuess_CameraTimeMax;
        CZoom = (ghostGuess_ZoomEnd - ghostGuess_ZoomStart) * rate + ghostGuess_ZoomStart;
        CRot.x = ghostGuess_RotStart.x + (ghostGuess_RotEnd.x - ghostGuess_RotStart.x) * rate;
        CRot.y = ghostGuess_RotStart.y + (ghostGuess_RotEnd.y - ghostGuess_RotStart.y) * rate;
        CRot.z = ghostGuess_RotStart.z + (ghostGuess_RotEnd.z - ghostGuess_RotStart.z) * rate;
        Center.x = ghostGuess_CenterStart.x + (ghostGuess_CenterEnd.x - ghostGuess_CenterStart.x) * rate;
        Center.y = ghostGuess_CenterStart.y + (ghostGuess_CenterEnd.y - ghostGuess_CenterStart.y) * rate;
        Center.z = ghostGuess_CenterStart.z + (ghostGuess_CenterEnd.z - ghostGuess_CenterStart.z) * rate;
    }
}
