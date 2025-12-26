// ============================================
// COMPLETE OpenGL Renderer with All Features
// ============================================

// ===== HEADER (openglwidget.h) =====

#ifndef OPENGLWIDGET_H
#define OPENGLWIDGET_H
#include <QDir>
#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLBuffer>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLTexture>
#include <QOpenGLFramebufferObject>  // NEW: For feedback mode
#include <QMatrix4x4>
#include <QVector3D>
#include <QTimer>
#include <QKeyEvent>
#include <QImage>
enum BackgroundMode {
    SPHERICAL_MAPPING,
    DIRECT_MAPPING
};
// ===== In openglwidget.h, at the top =====
struct TourWaypoint {
    QVector3D position;
    int targetFrameIndex; // The frame to look at from this waypoint
};
enum ObjectRenderMode {
    SOLID_COLOR,       // Just material diffuse
    UV_TEXTURE,        // Texture mapped with UV coords
    ENVIRONMENT_MAP    // Reflective environment mapping
};
class OpenGLWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit OpenGLWidget(QWidget *parent = nullptr);
    ~OpenGLWidget();

    // ADD THESE PUBLIC METHODS:
        void toggleLight1() { light1On = !light1On; update(); }
        void toggleLight2() { light2On = !light2On; update(); }
        void toggleBump() { bumpMappingEnabled = !bumpMappingEnabled; update(); }
        void toggleEnvMapping() {
            if (objectMode == ENVIRONMENT_MAP) objectMode = SOLID_COLOR;
            else objectMode = ENVIRONMENT_MAP;
            update();
        }
        void toggleFeedback() { feedbackMode = !feedbackMode; update(); }
        void toggleBackground() { drawBackground = !drawBackground; update(); }
        void toggleModelRotation() { modelRotationEnabled = !modelRotationEnabled; }
        void toggleCameraRotation() { cameraRotationEnabled = !cameraRotationEnabled; }

        void setBumpStrength(float val) { bumpStrength = val; update(); }
        void setFeedbackScale(float val) { feedbackScale = val; update(); }
        void setCameraDistance(float val) {
            cameraDistance = val;
            updateCameraFromAngles();
            update();
        }

        void cycleBumpTexture() {
            if (!bumpTextures.isEmpty()) {
                currentBumpIndex = (currentBumpIndex + 1) % (bumpTextures.size() + (feedbackMode ? 1 : 0));
                update();
            }
        }

        void cycleEnvTexture() {
            if (!envTextures.isEmpty()) {
                currentAmbientIndex = (currentAmbientIndex + 1) % (envTextures.size() + (feedbackMode ? 1 : 0));
                update();
            }
        }

        void nextObject() {
            if (!objPaths.isEmpty()) {
                currentObjIndex = (currentObjIndex + 1) % objPaths.size();
                switchToModelLazy(currentObjIndex);
            }
        }

        void prevObject() {
            if (!objPaths.isEmpty()) {
                currentObjIndex--;
                if (currentObjIndex < 0) currentObjIndex = objPaths.size() - 1;
                switchToModelLazy(currentObjIndex);
            }
        }

protected:

    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int w, int h) override;
    void keyPressEvent(QKeyEvent *event) override;
        void keyReleaseEvent(QKeyEvent *event) override; // ADD THIS LINE
        void mouseMoveEvent(QMouseEvent *event) override; // ADD THIS LINE

private:
            void loadFrameTextures();
            QMap<QString, QOpenGLTexture*> m_frameTextures;
        bool m_usePlasma=false;
    void exitExhibit();
        void enterExhibit(int exhibitIndex);
        void enterExhibit2(int exhibitIndex);

        void startTourStep();
        void exitExhibitAndContinueTour();

        QVector<TourWaypoint> m_tourPath;
         int m_tourCurrentWaypoint=0;
         QTimer *m_tourTimer; // A new, separate timer for tour events
         bool m_isTourMode;
         QVector3D light2Offset; //= QVector3D(-10.0f, 5.0f, 10.0f);
         QVector3D light3Offset;// = QVector3D(-10.0f, 5.0f, 10.0f);

        float light3Intensity = 1.0f;
        float light2Intensity = 1.0f;
        float generalLightIntensity = 1.0f;
    bool m_keyW, m_keyA, m_keyS, m_keyD;
        float orthoSize;
            QOpenGLShaderProgram *litFloorShaderProgram;
        QOpenGLVertexArrayObject phongFloorVao;
        QOpenGLBuffer phongFloorVbo;
        QOpenGLShaderProgram *debugShader;
            QOpenGLVertexArrayObject debugQuadVao;
            QOpenGLBuffer debugQuadVbo;

            struct GalleryFrame {
                QVector3D position;
                float yaw = 0.0f;
                int exhibitIndex = 0;
                QString texturePath; // <-- THE NEW ADDITION
            };
            enum GameState {
        STATE_GALLERY,
        STATE_EXHIBIT
    };
    GameState currentState;

    // First-person camera controls (for gallery mode)
    float cameraYaw;
    float cameraPitch;
    QVector3D cameraFront;
    int activeExhibitIndex; // Which artwork we are currently viewing

    float feedbackUVScale;    // For UV-space scaling
    float feedbackUVOffsetX;  // For panning
    float feedbackUVOffsetY;
    bool useImageScaling;     // Toggle between image vs UV scaling

    int frameCaptureCount;
    bool capturingFrames; // A flag to enable/disable continuous capture
        float partyHue; // For hue rotation, 0.0 to 360.0 degrees

    int rlight=255;
    int blight=200;
    int glight=100;
    bool partyModeEngaged=0;
    QColor party;
    QStringList objPaths;
    void switchToModelLazy(int index);
    void reloadCurrentModel();

    QOpenGLTexture* getCurrentUVTexture();

    BackgroundMode backgroundMode;
    ObjectRenderMode objectMode;

    // Current texture indices for each use
    int currentAmbientIndex;  // For background + environment reflections
    int currentUVIndex;       // For UV texture on object

    QOpenGLTexture* uvTexture;
    QOpenGLShaderProgram* directBgShader;

    QOpenGLTexture* getCurrentAmbientTexture();
    QOpenGLTexture* getCurrentBumpTexture();
    void renderBackgroundDirect();

    bool modelRotationEnabled;      // NEW: Toggle model rotation
    bool cameraRotationEnabled;      // NEW: Toggle model rotation

    float cfov= 45.0f; // current fov
    float cameraLatitude;           // NEW: Camera latitude
    float cameraLongitude;//(0.0f)           // NEW: Camera longitude
    float cameraDistance;//(15.0f)
    void updateCameraFromAngles();
    int indiceActualTexturaFondo = 0;
        QStringList bkgTexturePaths={
            "./texturs/bump3.jpg",
            "./texturs/fog.jpg",
        "./texturs/shrek.jpg",
        "./texturs/appl.jpg",
        "./texturs/demon2.jpg",
        "./texturs/genesis.jpg",
        "./texturs/unexpectedVariable.jpg",
        "./texturs/thisisfine.jpg"};
    // Shaders
    QOpenGLShaderProgram *shaderProgram;
    QOpenGLShaderProgram *backgroundShader;  // NEW: Separate shader for background

    // Buffers
    QOpenGLBuffer vbo;
    QOpenGLBuffer ebo;
    QOpenGLVertexArrayObject vao;

    // NEW: Background quad
    QOpenGLBuffer bgVbo;
    QOpenGLVertexArrayObject bgVao;

    // Textures
    QVector<QOpenGLTexture*> bumpTextures;    // Multiple bump maps
    QVector<QOpenGLTexture*> envTextures;     // Multiple environment maps
    QVector<QOpenGLTexture*> objectTextures;  // Multiple object textures

    int currentBumpIndex;
    int currentEnvIndex;
    int currentObjIndex;

    // NEW: Feedback mode
    QOpenGLFramebufferObject *feedbackFBO;
    QOpenGLTexture *feedbackTexture;
    bool feedbackMode;
    float feedbackScale;
    float feedbackRotation;

    // Model data
    QVector<QVector3D> vertices;
    QVector<QVector3D> normals;
    QVector<unsigned int> indices;

    QVector<QVector3D> verticesCuboide;
    QVector<std::array<int,3>> carasCuboide;
    QVector<QColor> colorCaras;
    bool normalesCacheValido;
    QVector<QVector3D> normalesVerticeCache;

    // Camera & transforms
    QMatrix4x4 modelMatrix;
    QMatrix4x4 viewMatrix;
    QMatrix4x4 projectionMatrix;

    QVector3D cameraPos;
    QVector3D cameraTarget;
    QVector3D cameraUp;

    // Lighting
    QVector3D light1Pos;
    QVector3D light1Color;
    bool light1On;

    QVector3D light2Pos;
    QVector3D light2Color;
    bool light2On;


    // Lighting
    QVector3D light3Pos;
    QVector3D light3Color;
    bool light3On;
    // Materials
    struct Material {
        QVector3D ambient;
        QVector3D diffuse;
        QVector3D specular;
        float shininess;
    };

 //   struct GalleryFrame {
   //     QVector3D position;
     //   float yaw = 0.0f; // Rotation around the Y-axis
     //   int exhibitIndex = 0; // Which exhibit this frame leads to
   // };
    Material material1;
    Material material2;
    Material material3;

    int matIndx;

    // Texture controls
    bool cursed;

    bool bumpMappingEnabled;
    float bumpStrength;
    bool drawBackground;  // NEW

    // Animation
    QTimer *timer;
    float rotationAngle;
    int tick;

    // Camera
    enum CameraPosition { Camera1, Camera2, Camera3 };
    CameraPosition currentCamera;

    // NEW: Gallery-specific rendering objects
    QOpenGLShaderProgram *galleryShaderProgram;
    QOpenGLVertexArrayObject galleryVao;
    QOpenGLBuffer galleryVbo;
    QOpenGLTexture *floorTexture;

    // NEW: Frame-specific rendering objects
       QVector<GalleryFrame> galleryFrames;
       QOpenGLVertexArrayObject frameVao;
       QOpenGLBuffer frameVbo;
       QOpenGLTexture *frameTexture; // A texture for the frame's image

    // Helper function for initialization
    void createGalleryGeometry();

    // NEW: Shadow Mapping objects
    // --- MODIFY SHADOW MAPPING OBJECTS ---
    QOpenGLShaderProgram *depthShaderProgram;
    // We need an array/vector of FBOs, one for each light
    QVector<QOpenGLFramebufferObject*> shadowFBOs;
    // We also need to store the matrices for each light
    QMatrix4x4 lightSpaceMatrix;
    GLuint shadowFBOHandle;
    GLuint shadowDepthTexture;
    QOpenGLFramebufferObject* shadowFBO;
    GLuint shadowFBOHandles[3];
    GLuint shadowDepthTextures[3];
    QMatrix4x4 lightSpaceMatrices[3];

    const unsigned int SHADOW_WIDTH = 1024, SHADOW_HEIGHT = 1024;
    const int NUM_SHADOW_CASTING_LIGHTS = 3; // Define the number of lights

    void createShadowMapResources();
    void createShadowMapResources2();
    void createShadowMapResources3();
    void createShadowMapResources5();
    void createShadowMapResourcesClaudio();


    // Helper functions
    bool loadOBJ(const QString& filename);
    QVector<QVector3D> calcularNormalesVertice();
    void setupCamera();
    void updateMatrices();
    void loadTextures();
    void createBackgroundQuad();
    void renderBackground();
        void renderScene(const QMatrix4x4& view, const QMatrix4x4& projection); // TO THIS
};

#endif

