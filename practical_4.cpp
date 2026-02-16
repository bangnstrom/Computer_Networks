#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
 
using namespace std;

/* =========================================================
   (a) STOP AND WAIT ARQ
   ========================================================= */
void stopAndWait(int totalFrames) {
    cout << "\n===== STOP AND WAIT ARQ =====\n";

    for (int i = 0; i < totalFrames; i++) {
        cout << "Sending Frame " << i << "...\n";

        int ack = rand() % 2;   // simulate ACK loss (0 or 1)

        if (ack) {
            cout << "ACK received for Frame " << i << "\n";
        } else {
            cout << "ACK lost! Resending Frame " << i << "...\n";
            i--;  // resend same frame
        }
    }
    cout << "All frames sent successfully (Stop-and-Wait)\n";
}


/* =========================================================
   (b) GO BACK N ARQ
   ========================================================= */
void goBackN(int totalFrames, int windowSize) {
    cout << "\n===== GO BACK N ARQ =====\n";

    int base = 0;

    while (base < totalFrames) {
        cout << "\nSending Window: ";
        for (int i = base; i < base + windowSize && i < totalFrames; i++) {
            cout << i << " ";
        }
        cout << endl;

        int lossFrame = rand() % windowSize;  // simulate random loss
        int lostAt = base + lossFrame;

        if (lostAt < totalFrames) {
            cout << "Frame " << lostAt << " lost!\n";
            cout << "Resending from Frame " << lostAt << endl;
            base = lostAt;  // Go back to lost frame
        } else {
            base += windowSize;
        }
    }

    cout << "All frames sent successfully (Go-Back-N)\n";
}


/* =========================================================
   (c) SELECTIVE REPEAT ARQ
   ========================================================= */
void selectiveRepeat(int totalFrames, int windowSize) {
    cout << "\n===== SELECTIVE REPEAT ARQ =====\n";

    vector<bool> received(totalFrames, false);
    int base = 0;

    while (base < totalFrames) {

        for (int i = base; i < base + windowSize && i < totalFrames; i++) {
            if (!received[i]) {
                cout << "Sending Frame " << i << endl;

                int ack = rand() % 2;  // simulate ACK loss

                if (ack) {
                    cout << "ACK received for Frame " << i << endl;
                    received[i] = true;
                } else {
                    cout << "Frame " << i << " lost. Will resend.\n";
                }
            }
        }

        while (base < totalFrames && received[base]) {
            base++;
        }
    }   

    cout << "All frames sent successfully (Selective Repeat)\n";
}


/* =========================================================
   MAIN FUNCTION
   ========================================================= */
int main() {
    srand(time(0));

    int totalFrames, windowSize;

    cout << "Enter total number of frames: ";
    cin >> totalFrames;

    cout << "Enter window size (for Go-Back-N and Selective Repeat): ";
    cin >> windowSize;

    stopAndWait(totalFrames);
    goBackN(totalFrames, windowSize);
    selectiveRepeat(totalFrames, windowSize);

    return 0;
}
