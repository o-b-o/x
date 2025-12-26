// renderizador de phon
#include "openglwidget.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <array>
#include <QtMath>
#include <QCoreApplication>
#include <QMouseEvent> // Make sure to include this at the top
OpenGLWidget::OpenGLWidget(QWidget *parent)
    : QOpenGLWidget(parent)
    , shaderProgram(nullptr)
    , backgroundShader(nullptr)
    , vbo(QOpenGLBuffer::VertexBuffer)
    , bgVbo(QOpenGLBuffer::VertexBuffer)
    , feedbackFBO(nullptr)
    , feedbackTexture(nullptr)
    , currentBumpIndex(0)
    , currentEnvIndex(0)
    , currentObjIndex(0)
    , rotationAngle(0.0f)
    , tick(0)
    , matIndx(0)
    , currentCamera(Camera1)
    , light1On(true)
    , light2On(true)
    , light3On(true)
    , bumpMappingEnabled(false)
    , bumpStrength(1.0f)
    , drawBackground(true)
    , partyModeEngaged(false) // Start party mode off
    , partyHue(0.0f) // Initial hue
    , feedbackMode(false)
    , feedbackScale(1.01f)
    , feedbackRotation(0.5f)
    , normalesCacheValido(false)
    , modelRotationEnabled(false)      // NEW: Toggle model rotation
    , cameraLatitude(20.0f)           // NEW: Camera latitude
    , cameraLongitude(0.0f)           // NEW: Camera longitude
    , cameraDistance(15.0f)           // NEW: Camera distance
    , backgroundMode(SPHERICAL_MAPPING)
    , frameCaptureCount(0)
    , capturingFrames(false)
    , uvTexture(nullptr)
         , objectMode(SOLID_COLOR)
         , currentAmbientIndex(0)
         , currentUVIndex(0)
         , directBgShader(nullptr)
    , feedbackUVScale(1.0f)
    , feedbackUVOffsetX(0.0f)
    , feedbackUVOffsetY(0.0f)
    , useImageScaling(false) // Default to UV scaling
    ,currentState(STATE_GALLERY)
    ,cameraYaw(-90.0f) // Start facing down the -Z axis
    ,cameraPitch(0.0f)
    ,cameraFront(QVector3D(0.0f, 0.0f, -1.0f))
    ,activeExhibitIndex(-1)
    , orthoSize(15.0f)
    , shadowFBOHandle(0)
    , shadowDepthTexture(0)

{



    m_isTourMode = false;
       m_tourCurrentWaypoint = 0;
       m_tourTimer = new QTimer(this);

       // Define the waypoints. Let's make one for every two frames.
     //  TourWaypoint wp1;
       //wp1.position = QVector3D(0.0f, 00.0f, 30.0f); // Starting point
       //wp1.targetFrameIndex = 0;
    /*   TourWaypoint wp2;
       wp2.position = QVector3D(10.0f, 0.0f, 10.0f); // Starting point
       wp2.targetFrameIndex = 1;
       TourWaypoint wp3;
       wp3.position = QVector3D(0.0f, -10.0f, 10.0f); // Starting point
       wp3.targetFrameIndex = 2;
       TourWaypoint wp4;
       wp4.position = QVector3D(-10.0f, 0.0f, 10.0f); // Starting point
       wp4.targetFrameIndex = 3;
       TourWaypoint wp5;
       wp5.position = QVector3D(7.0f, 7.0f, -100.0f); // Starting point
       wp5.targetFrameIndex = 4;
       TourWaypoint wp6;
       wp6.position = QVector3D(2.0f, 0.0f, 10.0f); // Starting point
       wp6.targetFrameIndex = 5;
       TourWaypoint wp7;
       wp7.position = QVector3D(0.0f, 2.0f, 10.0f); // Starting point
       wp7.targetFrameIndex = 6;
       TourWaypoint wp8;
       wp8.position = QVector3D(2.0f, 0.0f, 10.0f); // Starting point
       wp8.targetFrameIndex = 7;
*/
      // m_tourPath.append(wp1);


        m_keyW = m_keyA = m_keyS = m_keyD = false;
    setMouseTracking(true);
        setCursor(Qt::BlankCursor); // Hide the cursor for a more immersive feel

    // Define your object file paths
    objPaths = QStringList{
        "./objects/bunny.obj",
        "./objects/knuckles.obj",
        "./objects/Sphere_Patches.obj",
        "./objects/Sphere_Slices.obj",
        "./objects/Teapot.obj"
    };

    material1.ambient = QVector3D(0.0f, 0.0f, 0.0f);
    material1.diffuse = QVector3D(0.5f, 0.5f, 0.5f);
    material1.specular = QVector3D(0.7f, 0.7f, 0.7f);
    material1.shininess = 32.0f;

    material2.ambient = QVector3D(0.23125f, 0.23125f, 0.23125f);
    material2.diffuse = QVector3D(0.2775f, 0.2775f, 0.2775f);
    material2.specular = QVector3D(0.773911f, 0.773911f, 0.773911f);
    material2.shininess = 89.6f;

    material3.ambient = QVector3D(0.123125f, 0.123125f, 0.123125f);
    material3.diffuse = QVector3D(0.2775f, 0.2775f, 0.2775f);
    material3.specular = QVector3D(0.973911f, 0.973911f, 0.973911f);
    material3.shininess = 89.6f;

    light1Pos = QVector3D(20.0f, 10.0f, 10.0f);
    light1Color = QVector3D(1.0f, 1.0f, 1.0f);

    light2Pos = QVector3D(-10.0f, 5.0f, 10.0f);
    light2Color = QVector3D(1.0f, 0.3f, 1.0f);

    light3Pos = QVector3D(10.0f, 3.0f, 3.0f);
    light3Color = QVector3D(0.5f, 1.0f, 1.0f);

    light2Offset = light2Pos; //= QVector3D(-10.0f, 5.0f, 10.0f);
    light3Offset = light3Pos;// = QVector3D(-10.0f, 5.0f, 10.0f);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [this]() {
        if (modelRotationEnabled) {
            rotationAngle += 1.0f;
        }
        if (cameraRotationEnabled) {
            cameraLongitude+=0.5f;
        }
        if (partyModeEngaged) {
                    // Increment hue
                    partyHue += 3.0f; // Adjust speed as desired
                    if (partyHue >= 360.0f) {
                        partyHue -= 360.0f; // Keep hue in 0-360 range
                    }
                    // Convert HSV to RGB using QColor
                    QColor partyColor = QColor::fromHsvF(partyHue / 360.0f, 1.0f, 1.0f); // Full saturation, full value
                    light3Color = QVector3D(partyColor.redF(), partyColor.greenF(), partyColor.blueF());
                    material3.ambient = qSin(tick/16.0f)* QVector3D(0.123125f, 0.123125f, 0.123125f)+0.3*QVector3D(1.0f, 1.0f, 1.0);
                    material3.diffuse = qCos(tick/11.0f)*QVector3D(0.2775f, 0.2775f, 0.2775f)+0.3*QVector3D(1.0f, 1.0f, 1.0);
                    material3.specular = qSin(tick/13.0f)*QVector3D(0.973911f, 0.973911f, 0.973911f)+0.3*QVector3D(1.0f, 1.0f, 1.0);
                    material3.shininess = 89.6f;
                }

        // --- NEW: SMOOTH GALLERY MOVEMENT ---
        if (currentState == STATE_GALLERY&& !m_isTourMode) {
            const float cameraSpeed = 0.5f;
            QVector3D moveDir(0.0f, 0.0f, 0.0f);

            // Get our forward and right vectors, projected onto the floor
            QVector3D front = cameraFront;
            if(!cursed) {front.setY(0.0f); }// Zero out the vertical component
            front.normalize();
            QVector3D right = QVector3D::crossProduct(front, QVector3D(0.0f, 1.0f, 0.0f)).normalized();

            // Accumulate direction based on which keys are held down
            if (m_keyW) moveDir += front;
            if (m_keyS) moveDir -= front;
            if (m_keyA) moveDir -= right;
            if (m_keyD) moveDir += right;

            // This is the crucial part for correct diagonal speed
            if (moveDir.lengthSquared() > 0.0f) {
                moveDir.normalize();
                cameraPos += cameraSpeed * moveDir;
            }
        }
        // --- END OF NEW MOVEMENT LOGIC ---

        tick++;
        update();
    });
    timer->start(16);
    // --- NEW: Define the positions of our gallery frames ---
    // --- NEW: Define the 8 frames for the octagonal gallery ---

    // DON'T resize! Just create them properly from the start

    const float galleryRadius = 25.0f;
    const float frameHeight = 5.0f;
    // Define paths inline

    QStringList framePaths = {
        "./texturs/genesis.jpg",
        "./texturs/becoming.png",
        "./texturs/bellringerLoom.png",
        "./texturs/calculus.png",
        "./texturs/garden.png",
        "./texturs/escape.png",
        "./texturs/iseeu.png",
        "./texturs/light.jpg"
    };

    for (int i = 0; i < 8; ++i) {
        GalleryFrame frame;
        float angleDegrees = i * 45.0f;
        float angleRadians = qDegreesToRadians(angleDegrees);

        frame.position = QVector3D(sin(angleRadians) * galleryRadius,
                                  frameHeight,
                                  -cos(angleRadians) * galleryRadius);
        frame.yaw = -angleDegrees;
        frame.exhibitIndex = i % objPaths.size();
            frame.texturePath = framePaths[i];  // Direct assignment, no modulo neededframe.texturePath = mainGalleryPaths[i];  // <-- SET IT RIGHT HERE!
qDebug()<<framePaths[i];
        galleryFrames.append(frame);
    }

    m_tourPath.clear();

    for (int i = 0; i < galleryFrames.size(); ++i) {
        TourWaypoint wp;

        // Position the camera CLOSER to each frame
        // (your frames are at radius 25, so let's put camera at radius 15)
        float angle = qDegreesToRadians(i * 45.0f);
        wp.position = QVector3D(
            sin(angle) * 20.0f,  // Closer radius
            5.0f,                // Same height as frames
            -cos(angle) * 20.0f
        );

        wp.targetFrameIndex = i;

        m_tourPath.append(wp);
        qDebug() << "Added tour waypoint" << i << "at" << wp.position;
    }
    /*galleryFrames.resize(13); // Make sure the vector has 8 empty slots

    const float galleryRadius = 25.0f; // How far the frames are from the center
    const float frameHeight = 5.0f;   // How high they float

    for (int i = 0; i < 8; ++i) {
        GalleryFrame frame;
        float angleDegrees = i * 45.0f; // 360 / 8 = 45 degrees per frame
        float angleRadians = qDegreesToRadians(angleDegrees);

        // Position the frame on the circle
        frame.position = QVector3D(sin(angleRadians) * galleryRadius,
                                  frameHeight,
                                  -cos(angleRadians) * galleryRadius); // Use -cos so frame 0 is at the back

        // Rotate the frame to face the center of the room
        frame.yaw = -angleDegrees;

        // Assign an exhibit index. We'll use the objPaths index and wrap around.
        frame.exhibitIndex = i % objPaths.size();
//frame.texturePath = frameTexturePaths[i % frameTexturePaths.size()]; // Assign a texture path
        galleryFrames.append(frame);
    }*/
    // --- END of frame setup ---
    /*
    GalleryFrame frame1;
    frame1.position = QVector3D(0.0f, 5.0f, -30.0f); // Centered, in the distance
    frame1.exhibitIndex = 0; // Will load the bunny

    GalleryFrame frame2;
    frame2.position = QVector3D(-15.0f, 5.0f, -15.0f);
    frame2.yaw = 45.0f; // Angled to face the center
    frame2.exhibitIndex = 1; // Will load the dragon

    GalleryFrame frame3;
    frame3.position = QVector3D(15.0f, 5.0f, -15.0f);
    frame3.yaw = -45.0f; // Angled to face the center
    frame3.exhibitIndex = 2; // Will load the Teapot (or another model)

    galleryFrames.append(frame1);
    galleryFrames.append(frame2);
    galleryFrames.append(frame3);
*/
    setFocusPolicy(Qt::StrongFocus);
}

OpenGLWidget::~OpenGLWidget()
{
    makeCurrent();
    vbo.destroy();
    ebo.destroy();
    vao.destroy();
    bgVbo.destroy();
    bgVao.destroy();
    delete shaderProgram;
    delete backgroundShader;
        delete directBgShader;  // Add this
    delete galleryShaderProgram;
    galleryVbo.destroy();
    galleryVao.destroy();
    delete floorTexture;
    for (auto* tex : bumpTextures) delete tex;
    for (auto* tex : envTextures) delete tex;
    for (auto* tex : objectTextures) delete tex;
    delete feedbackFBO;
    delete feedbackTexture;
    // ...
    // ADD CLEANUP FOR FRAME OBJECTS
    frameVbo.destroy();
    frameVao.destroy();
    delete frameTexture;
    // ...
    phongFloorVbo.destroy();
    phongFloorVao.destroy();
    // --- NEW: Clean up raw OpenGL shadow resources ---
    // glDeleteFramebuffers(NUM_SHADOW_CASTING_LIGHTS, shadowFBOHandle);
     //glDeleteTextures(NUM_SHADOW_CASTING_LIGHTS, shadowDepthTexture);
    if (shadowFBOHandle) {
            glDeleteFramebuffers(1, &shadowFBOHandle);
        }
        if (shadowDepthTexture) {
            glDeleteTextures(1, &shadowDepthTexture);
        }
        for (int i = 0; i < 3; ++i) {
             if (shadowFBOHandles[i]) {
                 glDeleteFramebuffers(1, &shadowFBOHandles[i]);
             }
             if (shadowDepthTextures[i]) {
                 glDeleteTextures(1, &shadowDepthTextures[i]);
             }
         }

    doneCurrent();
}

void OpenGLWidget::mouseMoveEvent(QMouseEvent *event)
{   // Only process mouse look if we are in the gallery
    if (currentState != STATE_GALLERY) {
        return;
    }

    // Center of the widget
       QPoint center(width() / 2, height() / 2);

       // Calculate offset from the center
       float xoffset = event->pos().x() - center.x();
       float yoffset = center.y() - event->pos().y(); // Reversed y-coordinates

       // Re-center the cursor. IMPORTANT: this will trigger another mouseMoveEvent,
       // so we need to guard against infinite loops.
       // We can do this by checking if the position is already the center.
       if (event->pos() != center) {
           QCursor::setPos(mapToGlobal(center));
       }


       float sensitivity = 0.1f;
       xoffset *= sensitivity;
       yoffset *= sensitivity;

       cameraYaw += xoffset;
       cameraPitch += yoffset;

       // Constrain pitch
       if (cameraPitch > 89.0f) cameraPitch = 89.0f;
       if (cameraPitch < -89.0f) cameraPitch = -89.0f;

       // Update cameraFront vector
       QVector3D front;
       front.setX(cos(qDegreesToRadians(cameraYaw)) * cos(qDegreesToRadians(cameraPitch)));
       front.setY(sin(qDegreesToRadians(cameraPitch)));
       front.setZ(sin(qDegreesToRadians(cameraYaw)) * cos(qDegreesToRadians(cameraPitch)));
       cameraFront = front.normalized();

       // No need to call update() here, the timer already does it.
       // Calling it can sometimes lead to overly frequent redraws.
   }
// Enhanced OBJ loader (keeps your original logic + improvements):
bool OpenGLWidget::loadOBJ(const QString& filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "❌ No se pudo cargar archivo OBJ:" << filename;
        return false;
    }

    // Limpia los datos de objeto previos
    verticesCuboide.clear();
    carasCuboide.clear();
    colorCaras.clear();

    QVector<QVector3D> tempColors;
    int lineNumber = 0;
    int vertexCount = 0;
    int faceCount = 0;

    // Abrimos un stream para leer los componentes del archivo
    QTextStream in(&file);
    while (!in.atEnd()) {
        lineNumber++;
        QString line = in.readLine().trimmed();

        // Saltamos comentarios y líneas vacías
        if (line.startsWith("#") || line.isEmpty()) continue;

        // Separamos la línea usando espacios como marcadores
        QStringList parts = line.split(' ', QString::SkipEmptyParts);
        if (parts.isEmpty()) continue;

        // ===== VÉRTICE GEOMÉTRICO: v x y z [r g b] =====
        if (parts[0] == "v" && parts.size() >= 4) {
            float x = parts[1].toFloat();
            float y = parts[2].toFloat();
            float z = parts[3].toFloat();
            verticesCuboide.append(QVector3D(x, y, z));
            vertexCount++;

            // Si contiene color, cargarlos
            if (parts.size() >= 7) {
                float r = parts[4].toFloat();
                float g = parts[5].toFloat();
                float b = parts[6].toFloat();
                tempColors.append(QVector3D(r, g, b));
            } else {
                // De lo contrario cargar color blanco
                tempColors.append(QVector3D(1.0f, 1.0f, 1.0f));
            }
        }

        // ===== CARA: f v1[/vt1][/vn1] v2[/vt2][/vn2] v3[/vt3][/vn3] =====
        else if (parts[0] == "f" && parts.size() >= 4) {
            // Extrae los índices de los vértices de la cara
            QStringList v1parts = parts[1].split('/');
            QStringList v2parts = parts[2].split('/');
            QStringList v3parts = parts[3].split('/');

            // Los convierte a ints
            int idx0 = v1parts[0].toInt();
            int idx1 = v2parts[0].toInt();
            int idx2 = v3parts[0].toInt();

            // Manejamos índices negativos de cara (relativos al final de la lista de vértices)
            // Como arr[-n] en Python
            if (idx0 < 0) idx0 = verticesCuboide.size() + idx0;
            else idx0 = idx0 - 1; // Los índices OBJ empiezan en 1, no en 0

            if (idx1 < 0) idx1 = verticesCuboide.size() + idx1;
            else idx1 = idx1 - 1;

            if (idx2 < 0) idx2 = verticesCuboide.size() + idx2;
            else idx2 = idx2 - 1;

            // Si los índices están bien formateados y caben en el arreglo
            if (idx0 >= 0 && idx0 < verticesCuboide.size() &&
                idx1 >= 0 && idx1 < verticesCuboide.size() &&
                idx2 >= 0 && idx2 < verticesCuboide.size()) {

                // Añadir la cara definida por ellos
                carasCuboide.push_back({idx0, idx1, idx2});
                faceCount++;

                // Usar el promedio de colores definidos por esta cara
                QVector3D avgColor = (tempColors[idx0] + tempColors[idx1] + tempColors[idx2]) / 3.0f;
                colorCaras.push_back(QColor::fromRgbF(avgColor.x(), avgColor.y(), avgColor.z()));
            } else {
                qDebug() << "⚠️  Línea" << lineNumber << ": Índices fuera de rango"
                         << idx0 << idx1 << idx2;
            }

            // MEJORA: Manejar polígonos con más de 3 vértices (triangulación simple)
            if (parts.size() > 4) {
                for (int i = 4; i < parts.size(); i++) {
                    QStringList viparts = parts[i].split('/');
                    int idxi = viparts[0].toInt();

                    if (idxi < 0) idxi = verticesCuboide.size() + idxi;
                    else idxi = idxi - 1;

                    if (idxi >= 0 && idxi < verticesCuboide.size()) {
                        // Triangulación en abanico: v0, v(i-1), vi
                        carasCuboide.push_back({idx0,
                                                parts[i-1].split('/')[0].toInt() - 1,
                                                idxi});
                        faceCount++;

                        QVector3D avgColor = (tempColors[idx0] + tempColors[idxi]) / 2.0f;
                        colorCaras.push_back(QColor::fromRgbF(avgColor.x(), avgColor.y(), avgColor.z()));
                    }
                }
            }
        }
    }

    file.close();

    // Preparar datos para OpenGL
    vertices.clear();
    normals.clear();
    indices.clear();

    vertices = verticesCuboide;
    normals = calcularNormalesVertice();

    for (const auto& cara : carasCuboide) {
        indices.append(cara[0]);
        indices.append(cara[1]);
        indices.append(cara[2]);
    }

    // Invalida el caché para que se carguen de nuevo las normales
    normalesCacheValido = false;

    qDebug() << "✅ Se cargó el OBJ:" << filename;
    qDebug() << "   📊" << vertexCount << "vértices," << faceCount << "caras";

    return true;
}

void OpenGLWidget::initializeGL()
{
    initializeOpenGLFunctions();

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    // Load model
    QString objPath = "/home/buttface/working/GRAPH/objects/bunny.obj";
    if (!loadOBJ(objPath)) {
        qDebug() << "Failed to load OBJ";
        return;
    }

    qDebug() << "Loaded" << vertices.size() << "vertices";

    // Center and scale
    QVector3D center(0, 0, 0);
    for (const auto& v : vertices) center += v;
    if (vertices.size() > 0) center /= vertices.size();

    float maxDist = 0;
    for (auto& v : vertices) {
        v -= center;
        maxDist = qMax(maxDist, v.length());
    }
    if (maxDist > 0) {
        float scale = 5.0f / maxDist;
        for (auto& v : vertices) v *= scale;
    }

    // ===== OBJECT SHADER =====
    shaderProgram = new QOpenGLShaderProgram(this);

    const char* vertexShaderSource = R"(
        #version 330 core
        layout(location = 0) in vec3 position;
        layout(location = 1) in vec3 normal;

        out vec3 FragPos;
        out vec3 Normal;
        out vec2 TexCoords;

        // Output positions in light space for all lights
        out vec4 FragPosLightSpace1;
        out vec4 FragPosLightSpace2;
        out vec4 FragPosLightSpace3;

        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;

        // Light space matrices for all lights
        uniform mat4 lightSpaceMatrix1;
        uniform mat4 lightSpaceMatrix2;
        uniform mat4 lightSpaceMatrix3;

        void main()
        {
            FragPos = vec3(model * vec4(position, 1.0));
            Normal = mat3(model) * normal;

            vec3 normalized = normalize(position);
            TexCoords.x = 0.5 + atan(normalized.z, normalized.x) / (2.0 * 3.14159);
            TexCoords.y = 0.5 + asin(normalized.y) / 3.14159;

            gl_Position = projection * view * model * vec4(position, 1.0);

            // Calculate position in light space for each light
            FragPosLightSpace1 = lightSpaceMatrix1 * model * vec4(position, 1.0);
            FragPosLightSpace2 = lightSpaceMatrix2 * model * vec4(position, 1.0);
            FragPosLightSpace3 = lightSpaceMatrix3 * model * vec4(position, 1.0);
        }
    )";
    /* last working
    const char* vertexShaderSource = R"(
        #version 330 core
        layout(location = 0) in vec3 position;
        layout(location = 1) in vec3 normal;

        out vec3 FragPos;
        out vec3 Normal;
        out vec2 TexCoords;
        out vec4 FragPosLightSpace; // NEW: Pass position from light's perspective

        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;
        uniform mat4 lightSpaceMatrix; // NEW: The light's combined view/projection matrix

        void main()
        {
            FragPos = vec3(model * vec4(position, 1.0));
            Normal = mat3(model) * normal;

            vec3 normalized = normalize(position);
            TexCoords.x = 0.5 + atan(normalized.z, normalized.x) / (2.0 * 3.14159);
            TexCoords.y = 0.5 + asin(normalized.y) / 3.14159;

            gl_Position = projection * view * model * vec4(position, 1.0);
// NEW: Calculate position in light space
            FragPosLightSpace = lightSpaceMatrix * model * vec4(position, 1.0);
        }
    )";
*/

    // Replace your fragment shader with this:

    const char* fragmentShaderSource = R"(
        #version 330 core
        in vec3 FragPos;
        in vec3 Normal;
        in vec2 TexCoords;

        // Array of light space positions
        in vec4 FragPosLightSpace1;
        in vec4 FragPosLightSpace2;
        in vec4 FragPosLightSpace3;

        out vec4 FragColor;

        uniform vec3 viewPos;
        uniform vec3 light1Pos;
        uniform vec3 light1Color;
        uniform bool light1On;
        uniform vec3 light2Pos;
        uniform vec3 light2Color;
        uniform bool light2On;
        uniform vec3 light3Pos;
        uniform vec3 light3Color;
        uniform bool light3On;
uniform bool usePlasma;

uniform float time;
        uniform vec3 materialAmbient;
        uniform vec3 materialDiffuse;
        uniform vec3 materialSpecular;
        uniform float materialShininess;

        uniform sampler2D bumpMap;
        uniform sampler2D envMap;
        uniform sampler2D uvTexture;

        // Array of shadow maps
        uniform sampler2D shadowMap1;
        uniform sampler2D shadowMap2;
        uniform sampler2D shadowMap3;

        uniform bool useBumpMapping;
        uniform float bumpStrength;
        uniform bool useEnvMapping;
        uniform bool useUVTexture;

        vec3 getBumpedNormal(vec3 normal, vec2 uv)
        {
            if (!useBumpMapping) return normal;

            float texelSize = 1.0 / 512.0;
            float h0 = texture(bumpMap, uv).r;
            float hU = texture(bumpMap, uv + vec2(texelSize, 0.0)).r;
            float hV = texture(bumpMap, uv + vec2(0.0, texelSize)).r;

            float dU = (hU - h0) * bumpStrength;
            float dV = (hV - h0) * bumpStrength;

            vec3 normalized = normalize(FragPos);
            vec3 tangent = normalize(vec3(-normalized.z, 0.0, normalized.x));
            vec3 bitangent = cross(normal, tangent);

            vec3 perturbedNormal = normalize(
                tangent * (-dU) +
                bitangent * (-dV) +
                normal * 1.0
            );

            return perturbedNormal;
        }

        vec3 getEnvironmentColor(vec3 reflectDir)
        {
            float u = 0.5 + atan(reflectDir.z, reflectDir.x) / (2.0 * 3.14159);
            float v = 0.5 - asin(reflectDir.y) / 3.14159;
            return texture(envMap, vec2(u, v)).rgb;
        }

        // Shadow calculation for a specific light
        float calculateShadow(vec4 fragPosLightSpace, sampler2D shadowMap, vec3 normal, vec3 lightDir)
        {
            // Perform perspective divide
            vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;

            // Transform to [0,1] range
            projCoords = projCoords * 0.5 + 0.5;

            // If outside shadow map, no shadow
            if (projCoords.z > 1.0 ||
                projCoords.x < 0.0 || projCoords.x > 1.0 ||
                projCoords.y < 0.0 || projCoords.y > 1.0) {
                return 0.0;
            }

            // Current fragment depth
            float currentDepth = projCoords.z;

            // Adaptive bias based on surface angle to light
            float bias = max(0.005 * (1.0 - dot(normal, lightDir)), 0.001);

            // PCF (Percentage Closer Filtering) for soft shadows
            float shadow = 0.0;
            vec2 texelSize = 1.0 / textureSize(shadowMap, 0);

            for(int x = -1; x <= 1; ++x)
            {
                for(int y = -1; y <= 1; ++y)
                {
                    vec2 offset = vec2(x, y) * texelSize;
                    float pcfDepth = texture(shadowMap, projCoords.xy + offset).r;
                    shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;
                }
            }
            shadow /= 9.0;

            return shadow;
        }

        void main()
        {
            vec3 norm = normalize(Normal);
            norm = getBumpedNormal(norm, TexCoords);
            vec3 viewDir = normalize(viewPos - FragPos);

            vec3 baseColor;

            if (useUVTexture) {
                baseColor = texture(uvTexture, TexCoords).rgb;
            } else if (useEnvMapping) {
                vec3 reflectDir = reflect(-viewDir, norm);
                baseColor = getEnvironmentColor(reflectDir);
            } else {
                baseColor = materialDiffuse;
            }

if (usePlasma) {
    float plasma = sin(FragPos.x * 0.5 + time * 0.1) + sin(FragPos.y * 0.5 + time * 0.07);
    baseColor = vec3(plasma, sin(plasma + time * 0.05), cos(time * 0.12));
}
            vec3 ambient = materialAmbient * 0.3; // Ambient contribution
            vec3 diffuse = vec3(0.0);
            vec3 specular = vec3(0.0);

            // Light 1 (with shadows)
            if (light1On) {
                vec3 lightDir1 = normalize(light1Pos - FragPos);
                float diff1 = max(dot(norm, lightDir1), 0.0);

                // Calculate shadow for light 1
                float shadow = calculateShadow(FragPosLightSpace1, shadowMap1, norm, lightDir1);

                diffuse += light1Color * (diff1 * baseColor) * (1.0 - shadow);

                vec3 halfwayDir1 = normalize(lightDir1 + viewDir);
                float spec1 = pow(max(dot(norm, halfwayDir1), 0.0), materialShininess);
                specular += light1Color * (spec1 * materialSpecular) * (1.0 - shadow);
            }

            // Light 2 (with shadows)
            if (light2On) {
                vec3 lightDir2 = normalize(light2Pos - FragPos);
                float diff2 = max(dot(norm, lightDir2), 0.0);

                // Calculate shadow for light 2
                float shadow = calculateShadow(FragPosLightSpace2, shadowMap2, norm, lightDir2);

                diffuse += light2Color * (diff2 * baseColor) * (1.0 - shadow);

                vec3 halfwayDir2 = normalize(lightDir2 + viewDir);
                float spec2 = pow(max(dot(norm, halfwayDir2), 0.0), materialShininess);
                specular += light2Color * (spec2 * materialSpecular) * (1.0 - shadow);
            }

            // Light 3 (with shadows)
            if (light3On) {
                vec3 lightDir3 = normalize(light3Pos - FragPos);
                float diff3 = max(dot(norm, lightDir3), 0.0);

                // Calculate shadow for light 3
                float shadow = calculateShadow(FragPosLightSpace3, shadowMap3, norm, lightDir3);

                diffuse += light3Color * (diff3 * baseColor) * (1.0 - shadow);

                vec3 halfwayDir3 = normalize(lightDir3 + viewDir);
                float spec3 = pow(max(dot(norm, halfwayDir3), 0.0), materialShininess);
                specular += light3Color * (spec3 * materialSpecular) * (1.0 - shadow);
            }

            vec3 result = ambient + diffuse + specular;
            FragColor = vec4(result, 1.0);
        }
    )";
    // last working
    /*
    const char* fragmentShaderSource = R"(
        #version 330 core
        in vec3 FragPos;
        in vec3 Normal;
        in vec2 TexCoords;
        in vec4 FragPosLightSpace;

        out vec4 FragColor;

        uniform vec3 viewPos;
        uniform vec3 light1Pos;
        uniform vec3 light1Color;
        uniform bool light1On;
        uniform vec3 light2Pos;
        uniform vec3 light2Color;
        uniform bool light2On;
        uniform vec3 light3Pos;
        uniform vec3 light3Color;
        uniform bool light3On;

        uniform vec3 materialAmbient;
        uniform vec3 materialDiffuse;
        uniform vec3 materialSpecular;
        uniform float materialShininess;

        uniform sampler2D bumpMap;
        uniform sampler2D envMap;
        uniform sampler2D uvTexture;
        uniform sampler2D shadowMap;

        uniform bool useBumpMapping;
        uniform float bumpStrength;
        uniform bool useEnvMapping;
        uniform bool useUVTexture;

        vec3 getBumpedNormal(vec3 normal, vec2 uv)
        {
            if (!useBumpMapping) return normal;

            float texelSize = 1.0 / 512.0;
            float h0 = texture(bumpMap, uv).r;
            float hU = texture(bumpMap, uv + vec2(texelSize, 0.0)).r;
            float hV = texture(bumpMap, uv + vec2(0.0, texelSize)).r;

            float dU = (hU - h0) * bumpStrength;
            float dV = (hV - h0) * bumpStrength;

            vec3 normalized = normalize(FragPos);
            vec3 tangent = normalize(vec3(-normalized.z, 0.0, normalized.x));
            vec3 bitangent = cross(normal, tangent);

            vec3 perturbedNormal = normalize(
                tangent * (-dU) +
                bitangent * (-dV) +
                normal * 1.0
            );

            return perturbedNormal;
        }

        vec3 getEnvironmentColor(vec3 reflectDir)
        {
            float u = 0.5 + atan(reflectDir.z, reflectDir.x) / (2.0 * 3.14159);
            float v = 0.5 - asin(reflectDir.y) / 3.14159;
            return texture(envMap, vec2(u, v)).rgb;
        }

        float calculateShadow(vec4 fragPosLightSpace, vec3 normal, vec3 lightDir)
        {
            // Perform perspective divide
            vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;

            // Transform to [0,1] range
            projCoords = projCoords * 0.5 + 0.5;

            // If outside shadow map, no shadow
            if (projCoords.z > 1.0 ||
                projCoords.x < 0.0 || projCoords.x > 1.0 ||
                projCoords.y < 0.0 || projCoords.y > 1.0) {
                return 0.0;
            }

            // Current fragment depth
            float currentDepth = projCoords.z;

            // Adaptive bias based on surface angle to light
            float bias = max(0.005 * (1.0 - dot(normal, lightDir)), 0.001);

            // PCF (Percentage Closer Filtering) for soft shadows
            float shadow = 0.0;
            vec2 texelSize = 1.0 / textureSize(shadowMap, 0);

            for(int x = -1; x <= 1; ++x)
            {
                for(int y = -1; y <= 1; ++y)
                {
                    vec2 offset = vec2(x, y) * texelSize;
                    float pcfDepth = texture(shadowMap, projCoords.xy + offset).r;
                    shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;
                }
            }
            shadow /= 9.0;

            return shadow;
        }

        void main()
        {
            vec3 norm = normalize(Normal);
            norm = getBumpedNormal(norm, TexCoords);
            vec3 viewDir = normalize(viewPos - FragPos);

            vec3 baseColor;

            if (useUVTexture) {
                baseColor = texture(uvTexture, TexCoords).rgb;
            } else if (useEnvMapping) {
                vec3 reflectDir = reflect(-viewDir, norm);
                baseColor = getEnvironmentColor(reflectDir);
            } else {
                baseColor = materialDiffuse;
            }

            vec3 ambient = materialAmbient * 0.3; // Ambient contribution
            vec3 diffuse = vec3(0.0);
            vec3 specular = vec3(0.0);

            // Light 1 (with shadows)
            if (light1On) {
                vec3 lightDir1 = normalize(light1Pos - FragPos);
                float diff1 = max(dot(norm, lightDir1), 0.0);

                // Calculate shadow
                float shadow = calculateShadow(FragPosLightSpace, norm, lightDir1);

                diffuse += light1Color * (diff1 * baseColor) * (1.0 - shadow);

                vec3 halfwayDir1 = normalize(lightDir1 + viewDir);
                float spec1 = pow(max(dot(norm, halfwayDir1), 0.0), materialShininess);
                specular += light1Color * (spec1 * materialSpecular) * (1.0 - shadow);
            }

            // Light 2 (no shadows)
            if (light2On) {
                vec3 lightDir2 = normalize(light2Pos - FragPos);
                float diff2 = max(dot(norm, lightDir2), 0.0);
                diffuse += light2Color * (diff2 * baseColor);

                vec3 halfwayDir2 = normalize(lightDir2 + viewDir);
                float spec2 = pow(max(dot(norm, halfwayDir2), 0.0), materialShininess);
                specular += light2Color * (spec2 * materialSpecular);
            }

            // Light 3 (no shadows)
            if (light3On) {
                vec3 lightDir3 = normalize(light3Pos - FragPos);
                float diff3 = max(dot(norm, lightDir3), 0.0);
                diffuse += light3Color * (diff3 * baseColor);

                vec3 halfwayDir3 = normalize(lightDir3 + viewDir);
                float spec3 = pow(max(dot(norm, halfwayDir3), 0.0), materialShininess);
                specular += light3Color * (spec3 * materialSpecular);
            }

            vec3 result = ambient + diffuse + specular;
            FragColor = vec4(result, 1.0);
        }
    )";

    // last working
    */
    /*
    // UPDATE fragment shader to include UV texture mode:
    const char* fragmentShaderSource = R"(
        #version 330 core
        in vec3 FragPos;
        in vec3 Normal;
        in vec2 TexCoords;
        in vec4 FragPosLightSpace; // NEW: Received from vertex shader

        out vec4 FragColor;

        uniform vec3 viewPos;
        uniform vec3 light1Pos;
        uniform vec3 light1Color;
        uniform bool light1On;
        uniform vec3 light2Pos;
        uniform vec3 light2Color;
        uniform bool light2On;
        uniform vec3 light3Pos; // NEW
        uniform vec3 light3Color; // NEW
        uniform bool light3On; // NEW

        uniform vec3 materialAmbient;
        uniform vec3 materialDiffuse;
        uniform vec3 materialSpecular;
        uniform float materialShininess;

        uniform sampler2D bumpMap;
        uniform sampler2D envMap;
        uniform sampler2D uvTexture;
        uniform bool useBumpMapping;
        uniform float bumpStrength;
        uniform bool useEnvMapping;
        uniform bool useUVTexture;  // NEW

        uniform sampler2D shadowMap; // NEW: The shadow map texture

        vec3 getBumpedNormal(vec3 normal, vec2 uv)
        {
            if (!useBumpMapping) return normal;

            float texelSize = 1.0 / 512.0;
            float h0 = texture(bumpMap, uv).r;
            float hU = texture(bumpMap, uv + vec2(texelSize, 0.0)).r;
            float hV = texture(bumpMap, uv + vec2(0.0, texelSize)).r;

            float dU = (hU - h0) * bumpStrength;
            float dV = (hV - h0) * bumpStrength;

            vec3 normalized = normalize(FragPos);
            vec3 tangent = normalize(vec3(-normalized.z, 0.0, normalized.x));
            vec3 bitangent = cross(normal, tangent);

            vec3 perturbedNormal = normalize(
                tangent * (-dU) +
                bitangent * (-dV) +
                normal * 1.0
            );

            return perturbedNormal;
        }

        vec3 getEnvironmentColor(vec3 reflectDir)
        {
            float u = 0.5 + atan(reflectDir.z, reflectDir.x) / (2.0 * 3.14159);
            float v = 0.5 - asin(reflectDir.y) / 3.14159;
            return texture(envMap, vec2(u, v)).rgb;
        }
// NEW: Shadow calculation function
        float calculateShadow(vec4 fragPosLightSpace)
        {
            // Perform perspective divide
            vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
            // Transform to [0,1] range
            projCoords = projCoords * 0.5 + 0.5;

         // If the fragment is outside the light's view, it is NOT in shadow.
            if (any(lessThan(projCoords.xy, vec2(0.0))) || any(greaterThan(projCoords.xy, vec2(1.0)))) {
                return 0.0;
            }

            // Get closest depth from light's perspective (from shadow map)
            float closestDepth = texture(shadowMap, projCoords.xy).r;
            // Get current fragment's depth from light's perspective
            float currentDepth = projCoords.z;

            // Add a small bias to prevent "shadow acne"
            float bias = 0.005;

            // Check if current fragment is in shadow
            float shadow = currentDepth - bias > closestDepth ? 1.0 : 0.0;

            return shadow;
        }

        void main()
        {
            vec3 norm = normalize(Normal);
            norm = getBumpedNormal(norm, TexCoords);
     // --- FINAL DEBUG TEST ---
            // Let's visualize the depth value that *would* be written.
            // gl_FragCoord.z contains the depth value in [0,1] range
            // after all transformations.
           // FragColor = vec4(vec3(gl_FragCoord.z), 1.0);
            //2return;
 // FragColor = vec4(light1Pos / 20.0, 1.0);
   // return;
    //FragColor = vec4(lightDir1 * 0.5 + 0.5, 1.0);
//    float diff1 = max(dot(norm, lightDir1), 0.0);

    // DEBUG: visualize the diffuse term
   // FragColor = vec4(vec3(diff1), 1.0);
//  //  FragColor = vec4(norm * 0.5 + 0.5, 1.0);
//FragColor = vec4(FragPos * 0.1, 1.0);
//FragColor = vec4(light1Pos * 0.1, 1.0);
//vec3 lightDir1 = normalize(light1Pos - FragPos);
//FragColor = vec4(lightDir1 * 0.1, 1.0);

  //  return; // skip all the lighting


vec3 viewDir = normalize(viewPos - FragPos);

            vec3 baseColor;

            // NEW: Priority order for base color
            if (useUVTexture) {
                // UV texture mode - use spherical coordinates
                baseColor = texture(uvTexture, TexCoords).rgb;
            } else if (useEnvMapping) {
                // Environment mapping mode
                vec3 reflectDir = reflect(-viewDir, norm);
                baseColor = getEnvironmentColor(reflectDir);
            } else {
                // Material diffuse color
                baseColor = materialDiffuse;
            }

            vec3 ambient = materialAmbient;
            vec3 diffuse = vec3(0.0);
            vec3 specular = vec3(0.0);
            //float shadow = 0.0; // Force everything to be lit (1.0 - 0.0 = 1.0)
            // NEW: Calculate shadow factor once
            float shadow = calculateShadow(FragPosLightSpace);

if (light1On) {
  //  diffuse += vec3(1.0, 0.0, 0.0); // should make everything red
    vec3 lightDir1 = normalize(light1Pos - FragPos);
    float diff1 = max(dot(norm, lightDir1), 0.0);
    diffuse += light1Color*(diff1 * baseColor) * (1.0 - shadow);

    vec3 halfwayDir1 = normalize(lightDir1 + viewDir);
    float spec1 = pow(max(dot(norm, halfwayDir1), 0.0), materialShininess);
    specular += light1Color*(spec1 * materialSpecular) * (1.0 - shadow);
}



            if (light2On) {
                vec3 lightDir2 = normalize(light2Pos - FragPos);
                float diff2 = max(dot(norm, lightDir2), 0.0);
                diffuse += light2Color * (diff2 * baseColor);

                vec3 halfwayDir2 = normalize(lightDir2 + viewDir);
                float spec2 = pow(max(dot(norm, halfwayDir2), 0.0), materialShininess);
                specular += light2Color * (spec2 * materialSpecular);
            }
            // NEW: Light 3
            if (light3On) {
                vec3 lightDir3 = normalize(light3Pos - FragPos);
                float diff3 = max(dot(norm, lightDir3), 0.0);
                diffuse += light3Color * (diff3 * baseColor); // Use light3Color

                vec3 halfwayDir3 = normalize(lightDir3 + viewDir);
                float spec3 = pow(max(dot(norm, halfwayDir3), 0.0), materialShininess);
                specular += light3Color * (spec3 * materialSpecular); // Use light3Color
            }
            vec3 result = ambient + diffuse + specular;
            FragColor = vec4(result, 1.0);
        }
    )";

*/
    shaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex, vertexShaderSource);
    shaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentShaderSource);
    shaderProgram->link();

    // ===== BACKGROUND SHADER =====
    backgroundShader = new QOpenGLShaderProgram(this);

    const char* bgVertexShader = R"(
        #version 330 core
        layout(location = 0) in vec2 position;
        out vec2 TexCoords;

        void main()
        {
            TexCoords = position * 0.5 + 0.5;
            gl_Position = vec4(position, 0.999, 1.0);
        }
    )";

    const char* bgFragmentShader = R"(
        #version 330 core
        in vec2 TexCoords;
        out vec4 FragColor;

        uniform sampler2D backgroundTexture;
        uniform vec3 cameraPos;
        uniform vec3 cameraTarget;
        uniform vec3 cameraUp;
        uniform float fov;
        uniform float aspectRatio;

        vec3 getEnvironmentColor(vec3 rayDir, sampler2D envMap)
        {
            float u = 0.5 + atan(rayDir.z, rayDir.x) / (2.0 * 3.14159);
            float v = 0.5 - asin(rayDir.y) / 3.14159;
            return texture(envMap, vec2(u, v)).rgb;
        }

        void main()
        {
            vec3 forward = normalize(cameraTarget - cameraPos);
            vec3 right = normalize(cross(forward, cameraUp));
            vec3 up = cross(right, forward);

            float ndcX = TexCoords.x * 2.0 - 1.0;
            float ndcY = 1.0 - TexCoords.y * 2.0;

            float tanHalfFov = tan(radians(fov) * 0.5);
            float viewX = ndcX * aspectRatio * tanHalfFov;
            float viewY = ndcY * tanHalfFov;

            vec3 rayDir = normalize(forward + right * viewX + up * viewY);

            vec3 color = getEnvironmentColor(rayDir, backgroundTexture);
            FragColor = vec4(color, 1.0);
        }
    )";

    backgroundShader->addShaderFromSourceCode(QOpenGLShader::Vertex, bgVertexShader);
    backgroundShader->addShaderFromSourceCode(QOpenGLShader::Fragment, bgFragmentShader);
    backgroundShader->link();
    qDebug() << "Testing UV-scaled shader...";


    qDebug() << "✓ UV-scaled shader compiled successfully!";

    // Now replace the old directBgShader
    directBgShader = new QOpenGLShaderProgram(this);

    const char* directVert = R"(
        #version 330 core
        layout(location = 0) in vec2 position;
        out vec2 TexCoords;

        void main() {
            TexCoords = position * 0.5 + 0.5;
            gl_Position = vec4(position, 0.999, 1.0);
        }
    )";

    const char* directFrag = R"(
        #version 330 core
        in vec2 TexCoords;
        out vec4 FragColor;

        uniform sampler2D backgroundTexture;
        uniform float uvScale;
        uniform vec2 uvOffset;

        void main() {
            vec2 centeredUV = TexCoords - 0.5;
            vec2 scaledUV = centeredUV / uvScale;
            vec2 finalUV = scaledUV + 0.5 + uvOffset;

            FragColor = texture(backgroundTexture, finalUV);
        }
    )";
    if (!directBgShader->addShaderFromSourceCode(QOpenGLShader::Vertex, directVert)) {
         qDebug() << "ERROR: Direct vertex shader:" << directBgShader->log();
     }

     if (!directBgShader->addShaderFromSourceCode(QOpenGLShader::Fragment, directFrag)) {
         qDebug() << "ERROR: Direct fragment shader:" << directBgShader->log();
     }

     if (!directBgShader->link()) {
         qDebug() << "ERROR: Direct shader link:" << directBgShader->log();
     } else {
         qDebug() << "✓ Direct background shader with UV scaling compiled";
     }
        directBgShader->addShaderFromSourceCode(QOpenGLShader::Vertex, directVert);
        directBgShader->addShaderFromSourceCode(QOpenGLShader::Fragment, directFrag);
        directBgShader->link();

        qDebug() << "Direct background shader with UV scaling compiled";


    
    qDebug() << "Shaders compiled";

    // ===== SETUP OBJECT BUFFERS =====
    vao.create();
    vao.bind();

    QVector<float> vertexData;
    for (int i = 0; i < vertices.size(); ++i) {
        vertexData.append(vertices[i].x());
        vertexData.append(vertices[i].y());
        vertexData.append(vertices[i].z());
        vertexData.append(normals[i].x());
        vertexData.append(normals[i].y());
        vertexData.append(normals[i].z());
    }

    vbo.create();
    vbo.bind();
    vbo.allocate(vertexData.constData(), vertexData.size() * sizeof(float));

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));

    ebo = QOpenGLBuffer(QOpenGLBuffer::IndexBuffer);
    ebo.create();
    ebo.bind();
    ebo.allocate(indices.constData(), indices.size() * sizeof(unsigned int));

    // ===== CREATE BACKGROUND QUAD =====
    createBackgroundQuad();

    // ===== LOAD TEXTURES =====
    loadTextures();

    setupCamera();
    // ADD THIS CALL AT THE END
       createGalleryGeometry();
    createShadowMapResources(); // ADD THIS CALL


    // --- CALL THE NEW FUNCTION HERE ---
    loadFrameTextures();
    // ===================================================================================== end of initialization!


    qDebug() << "Initialization complete";

    /*
    // ...
        qDebug() << "Initialization complete";

        // --- NEW: SETUP DEBUG QUAD ---
        debugShader = new QOpenGLShaderProgram(this);
        const char* debugVert = R"(
            #version 330 core
            layout (location = 0) in vec2 aPos;
            layout (location = 1) in vec2 aTexCoords;
            out vec2 TexCoords;
            void main() {
                gl_Position = vec4(aPos.x, aPos.y, 0.0, 1.0);
                TexCoords = aTexCoords;
            }
        )";
        const char* debugFrag = R"(
            #version 330 core
            out vec4 FragColor;
            in vec2 TexCoords;
            uniform sampler2D debugTexture;
            void main() {
                // The shadow map stores depth, which is a single value (r).
                float depthValue = texture(debugTexture, TexCoords).r;
                FragColor = vec4(vec3(depthValue), 1.0);
            }
        )";
        debugShader->addShaderFromSourceCode(QOpenGLShader::Vertex, debugVert);
        debugShader->addShaderFromSourceCode(QOpenGLShader::Fragment, debugFrag);
        debugShader->link();

        float quadVertices[] = {
            // positions   // texCoords
            -1.0f,  1.0f,  0.0f, 1.0f,
            -1.0f, -0.0f,  0.0f, 0.0f,
             1.0f,  1.0f,  1.0f, 1.0f,
             1.0f, -0.0f,  1.0f, 0.0f,
        };
        debugQuadVao.create();
        debugQuadVbo.create();
        debugQuadVao.bind();
        debugQuadVbo.bind();
        debugQuadVbo.allocate(quadVertices, sizeof(quadVertices));
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
        debugQuadVao.release();
        */
}

void OpenGLWidget::createBackgroundQuad()
{
    float bgVertices[] = {
        -1.0f, -1.0f,
         1.0f, -1.0f,
        -1.0f,  1.0f,
         1.0f,  1.0f
    };

    bgVao.create();
    bgVao.bind();

    bgVbo.create();
    bgVbo.bind();
    bgVbo.allocate(bgVertices, sizeof(bgVertices));

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);

    bgVao.release();
}
/*
void OpenGLWidget::loadTextures()
{
    QStringList bumpPaths = {
        "/home/buttface/working/GRAPH/bump3.jpg",
        "/home/buttface/working/GRAPH/bump.jpg",
        "/home/buttface/working/GRAPH/bump2.jpg"
    };

    for (const QString& path : bumpPaths) {
        QImage img(path);
        if (!img.isNull()) {
            QOpenGLTexture* tex = new QOpenGLTexture(img.mirrored());
            tex->setMinificationFilter(QOpenGLTexture::Linear);
            tex->setMagnificationFilter(QOpenGLTexture::Linear);
            tex->setWrapMode(QOpenGLTexture::Repeat);
            bumpTextures.append(tex);
            qDebug() << "Loaded bump:" << path;
        }
    }

    QStringList envPaths = bkgTexturePaths;
    for (const QString& path : envPaths) {
        QImage img(path);
        if (!img.isNull()) {
            QOpenGLTexture* tex = new QOpenGLTexture(img.mirrored());
            tex->setMinificationFilter(QOpenGLTexture::Linear);
            tex->setMagnificationFilter(QOpenGLTexture::Linear);
            tex->setWrapMode(QOpenGLTexture::Repeat);
            envTextures.append(tex);
            qDebug() << "Loaded environment:" << path;
        }
    }
}
*/
// MODIFY loadTextures() to include feedback placeholder:
void OpenGLWidget::loadTextures()
{
    // Load bump maps
    QStringList bumpPaths = {
        "./texturs/bump3.jpg",
       // "./texturs/fog.jpg",
        "./texturs/shrek.jpg",
        "./texturs/thisisfine.jpg",
        "./texturs/demon2.jpg",
        "./texturs/light.jpg",
        "./texturs/genesis.jpg",
        "./texturs/reign.jpg",
        "./texturs/unexpectedVariable.jpg",
        // Feedback will be added dynamically at index 3
    };

    for (const QString& path : bumpPaths) {
        QImage img(path);
        if (!img.isNull()) {
            QOpenGLTexture* tex = new QOpenGLTexture(img.mirrored());
            tex->setMinificationFilter(QOpenGLTexture::Linear);
            tex->setMagnificationFilter(QOpenGLTexture::Linear);
            tex->setWrapMode(QOpenGLTexture::Repeat);
            bumpTextures.append(tex);
            qDebug() << "Loaded bump:" << path;
        }
    }

    // Load environment/ambient maps
    QStringList envPaths = bkgTexturePaths;
    for (const QString& path : envPaths) {
        QImage img(path);
        if (!img.isNull()) {
            QOpenGLTexture* tex = new QOpenGLTexture(img.mirrored());
            tex->setMinificationFilter(QOpenGLTexture::Linear);
            tex->setMagnificationFilter(QOpenGLTexture::Linear);
            tex->setWrapMode(QOpenGLTexture::Repeat);
            envTextures.append(tex);
            qDebug() << "Loaded environment:" << path;
        }
    }

    // Add a placeholder for feedback texture
    // (will be replaced when feedback is active)
    qDebug() << "Note: Feedback texture will be available after enabling feedback mode (F)";
}



//NEW: Render background in direct mode (no spherical projection)
// REMOVE the old renderBackgroundDirect() that creates shader on-the-fly
// Replace with simpler version:
void OpenGLWidget::renderBackgroundDirect()
{
    if (!directBgShader) return;

    directBgShader->bind();

    glActiveTexture(GL_TEXTURE0);
    getCurrentAmbientTexture()->bind();
    directBgShader->setUniformValue("backgroundTexture", 0);

    // Pass UV transformation parameters
    directBgShader->setUniformValue("uvScale", feedbackUVScale);
    directBgShader->setUniformValue("uvOffset", QVector2D(feedbackUVOffsetX, feedbackUVOffsetY));

    bgVao.bind();
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    bgVao.release();

    directBgShader->release();
}
QOpenGLTexture* OpenGLWidget::getCurrentAmbientTexture()
{
    // envTextures array is used for ambient/environment
    if (currentAmbientIndex >= envTextures.size() && feedbackTexture) {
        return feedbackTexture;
    }
    int idx = qMin(currentAmbientIndex, envTextures.size() - 1);
    return envTextures[idx];
}
// NEW: Helper to get current bump texture (includes feedback)
QOpenGLTexture* OpenGLWidget::getCurrentBumpTexture()
{
    // bumpTextures array is used for bump mapping
    if (currentBumpIndex >= bumpTextures.size() && feedbackTexture) {
        return feedbackTexture;
    }
    int idx = qMin(currentBumpIndex, bumpTextures.size() - 1);
    return bumpTextures[idx];
}

QOpenGLTexture* OpenGLWidget::getCurrentUVTexture()
{
    // envTextures array is ALSO used for UV texture (reusing same array)
    if (currentUVIndex >= envTextures.size() && feedbackTexture) {
        return feedbackTexture;
    }
    int idx = qMin(currentUVIndex, envTextures.size() - 1);
    return envTextures[idx];
}
// MODIFY renderBackground() for direct/spherical modes:
void OpenGLWidget::renderBackground()
{
    if (!drawBackground || envTextures.isEmpty()) return;

    glDepthMask(GL_FALSE);
    glDisable(GL_DEPTH_TEST);

    if (backgroundMode == DIRECT_MAPPING) {
        // ===== DIRECT MODE: Just draw texture as-is =====
        // Use a simple shader that doesn't do spherical projection
        renderBackgroundDirect();
    } else {
        // ===== SPHERICAL MODE: Current implementation =====
        backgroundShader->bind();

        glActiveTexture(GL_TEXTURE0);
        getCurrentAmbientTexture()->bind();
        backgroundShader->setUniformValue("backgroundTexture", 0);

        backgroundShader->setUniformValue("cameraPos", cameraPos);
        backgroundShader->setUniformValue("cameraTarget", cameraTarget);
        backgroundShader->setUniformValue("cameraUp", cameraUp);
        backgroundShader->setUniformValue("fov", cfov);
        backgroundShader->setUniformValue("aspectRatio", (float)width() / height());

        bgVao.bind();
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        bgVao.release();

        backgroundShader->release();
    }

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
}


/*
void OpenGLWidget::renderBackground()
{
    if (!drawBackground || envTextures.isEmpty()) return;

    glDepthMask(GL_FALSE);
    glDisable(GL_DEPTH_TEST);

    backgroundShader->bind();

    // NEW: Choose texture based on feedback toggle
    glActiveTexture(GL_TEXTURE0);
    if (useFeedbackForBackground && feedbackTexture) {
        feedbackTexture->bind();
    } else {
        envTextures[currentEnvIndex]->bind();
    }
    backgroundShader->setUniformValue("backgroundTexture", 0);

    backgroundShader->setUniformValue("cameraPos", cameraPos);
    backgroundShader->setUniformValue("cameraTarget", cameraTarget);
    backgroundShader->setUniformValue("cameraUp", cameraUp);
    backgroundShader->setUniformValue("fov", cfov);
    backgroundShader->setUniformValue("aspectRatio", (float)width() / height());

    bgVao.bind();
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    bgVao.release();

    backgroundShader->release();

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
}
*/


/*
void OpenGLWidget::renderScene()
{
    shaderProgram->bind();

    updateMatrices();
    updateCameraFromAngles();


    shaderProgram->setUniformValue("model", modelMatrix);
    shaderProgram->setUniformValue("view", viewMatrix);
    shaderProgram->setUniformValue("projection", projectionMatrix);
    shaderProgram->setUniformValue("viewPos", cameraPos);

    shaderProgram->setUniformValue("light1Pos", light1Pos);
    shaderProgram->setUniformValue("light1Color", light1Color);
    shaderProgram->setUniformValue("light1On", light1On);

    shaderProgram->setUniformValue("light2Pos", light2Pos);
    shaderProgram->setUniformValue("light2Color", light2Color);
    shaderProgram->setUniformValue("light2On", light2On);

    shaderProgram->setUniformValue("light3Pos", light3Pos);
    shaderProgram->setUniformValue("light3Color", light3Color);
    shaderProgram->setUniformValue("light3On", light3On);

    Material& mat = matIndx == 1 ? material1 : matIndx==2 ?  material2 : material3;
    shaderProgram->setUniformValue("materialAmbient", mat.ambient);
    shaderProgram->setUniformValue("materialDiffuse", mat.diffuse);
    shaderProgram->setUniformValue("materialSpecular", mat.specular);
    shaderProgram->setUniformValue("materialShininess", mat.shininess);

    shaderProgram->setUniformValue("useBumpMapping", bumpMappingEnabled);
    shaderProgram->setUniformValue("bumpStrength", bumpStrength);
    shaderProgram->setUniformValue("useEnvMapping", envMappingEnabled);

    // NEW: Bind bump texture (feedback or regular)
    if (!bumpTextures.isEmpty()) {
        glActiveTexture(GL_TEXTURE0);
        if (useFeedbackForBump && feedbackTexture) {
            feedbackTexture->bind();
        } else {
            bumpTextures[currentBumpIndex]->bind();
        }
        shaderProgram->setUniformValue("bumpMap", 0);
    }

    // NEW: Bind environment texture (feedback or regular)
    if (!envTextures.isEmpty()) {
        glActiveTexture(GL_TEXTURE1);
        if (useFeedbackForEnv && feedbackTexture) {
            feedbackTexture->bind();
        } else {
            envTextures[currentEnvIndex]->bind();
        }
        shaderProgram->setUniformValue("envMap", 1);
    }

    vao.bind();
    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, nullptr);
    vao.release();

    shaderProgram->release();
}
)
*/

// MODIFY renderScene() to use linked textures:
void OpenGLWidget::renderScene(const QMatrix4x4& view, const QMatrix4x4& projection)
{
    //shaderProgram->bind();

    updateMatrices();
    updateCameraFromAngles();
    shaderProgram->bind();  // <-- Make sure this is at the TOP
    shaderProgram->setUniformValue("model", modelMatrix);
    shaderProgram->setUniformValue("view", view);           // <-- USE THE ARGUMENT
    shaderProgram->setUniformValue("projection", projection); // <-- USE THE ARGUMENT

    // Set light space matrices
      shaderProgram->setUniformValue("lightSpaceMatrix1", generalLightIntensity* lightSpaceMatrices[0]);
      shaderProgram->setUniformValue("lightSpaceMatrix2", lightSpaceMatrices[1]);
      shaderProgram->setUniformValue("lightSpaceMatrix3", lightSpaceMatrices[2]);


    shaderProgram->setUniformValue("viewPos", cameraPos);

    shaderProgram->setUniformValue("light1Pos", light1Pos);
    GLint loc = shaderProgram->uniformLocation("light1Pos");
   // qDebug() << "light1Pos uniform location:" << loc;
    if (loc == -1) {
        qDebug() << "ERROR: light1Pos uniform not found!";
    }
    shaderProgram->setUniformValue("light1Color", light1Color*generalLightIntensity);
    shaderProgram->setUniformValue("light1On", light1On);

    shaderProgram->setUniformValue("light2Pos", light2Pos);
    shaderProgram->setUniformValue("light2Color", light2Color*light2Intensity);
    shaderProgram->setUniformValue("light2On", light2On);

    shaderProgram->setUniformValue("light3Pos", light3Pos);
    shaderProgram->setUniformValue("light3Color", light3Color*light3Intensity);
    shaderProgram->setUniformValue("light3On", light3On);

    Material& mat = matIndx == 1 ? material1 : matIndx==2 ?  material2 : material3;
    shaderProgram->setUniformValue("materialAmbient", mat.ambient);
    shaderProgram->setUniformValue("materialDiffuse", mat.diffuse);
    shaderProgram->setUniformValue("materialSpecular", mat.specular);
    shaderProgram->setUniformValue("materialShininess", mat.shininess);

    // Set render mode flags based on objectMode
    shaderProgram->setUniformValue("useBumpMapping", bumpMappingEnabled);
    shaderProgram->setUniformValue("bumpStrength", bumpStrength);
    shaderProgram->setUniformValue("useEnvMapping", objectMode == ENVIRONMENT_MAP);
    shaderProgram->setUniformValue("useUVTexture", objectMode == UV_TEXTURE);
    shaderProgram->setUniformValue("useUVTexture", objectMode == UV_TEXTURE);
    shaderProgram->setUniformValue("useEnvMapping", objectMode == ENVIRONMENT_MAP);
    // Bind bump texture
    glActiveTexture(GL_TEXTURE0);
    getCurrentBumpTexture()->bind();
    shaderProgram->setUniformValue("bumpMap", 0);

    // Bind environment texture (for reflections - uses ambient array)
    glActiveTexture(GL_TEXTURE1);
    getCurrentAmbientTexture()->bind();
    shaderProgram->setUniformValue("envMap", 1);

    // Bind UV texture (uses UV index into same array)
    glActiveTexture(GL_TEXTURE2);
    getCurrentUVTexture()->bind();
    shaderProgram->setUniformValue("uvTexture", 2);
    // Bind shadow maps
        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_2D, shadowDepthTextures[0]);
        shaderProgram->setUniformValue("shadowMap1", 3);

        glActiveTexture(GL_TEXTURE4);
        glBindTexture(GL_TEXTURE_2D, shadowDepthTextures[1]);
        shaderProgram->setUniformValue("shadowMap2", 4);

        glActiveTexture(GL_TEXTURE5);
        glBindTexture(GL_TEXTURE_2D, shadowDepthTextures[2]);
        shaderProgram->setUniformValue("shadowMap3", 5);
        shaderProgram->setUniformValue("usePlasma", m_usePlasma);

    vao.bind();
    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, nullptr);
    vao.release();

    //shaderProgram->release();
}

void OpenGLWidget::createShadowMapResources()
{
    // 1. Create the depth shader (same as before)
    depthShaderProgram = new QOpenGLShaderProgram(this);
    const char* depthVertexShader = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        uniform mat4 lightSpaceMatrix;
        uniform mat4 model;
        void main() {
            gl_Position = lightSpaceMatrix * model * vec4(aPos, 1.0);
        }
    )";
    const char* depthFragmentShader = R"(
        #version 330 core
        void main() {
            // Depth is automatically written
        }
    )";
    depthShaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex, depthVertexShader);
    depthShaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment, depthFragmentShader);

    if (!depthShaderProgram->link()) {
        qDebug() << "❌ Depth shader link error:" << depthShaderProgram->log();
        return;
    }
    qDebug() << "✓ Depth shader compiled";

    // 2. Create depth textures and FBOs for EACH light
    for (int i = 0; i < 3; ++i) {
        // Create depth texture
        glGenTextures(1, &shadowDepthTextures[i]);
        if (feedbackTexture) {
            glBindTexture(GL_TEXTURE_2D, feedbackTexture->textureId());
        }else{        glBindTexture(GL_TEXTURE_2D, shadowDepthTextures[i]);
}
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24,
                     SHADOW_WIDTH, SHADOW_HEIGHT, 0,
                     GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

        GLfloat borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

        qDebug() << "✓ Created shadow depth texture #" << i;

        // Create framebuffer
        glGenFramebuffers(1, &shadowFBOHandles[i]);
        glBindFramebuffer(GL_FRAMEBUFFER, shadowFBOHandles[i]);

        // Attach depth texture
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                              GL_TEXTURE_2D, shadowDepthTextures[i], 0);
        glDrawBuffer(GL_NONE);
        glReadBuffer(GL_NONE);

        // Check if framebuffer is complete
        GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
        if (status != GL_FRAMEBUFFER_COMPLETE) {
            qDebug() << "❌ Shadow FBO #" << i << " NOT complete! Status:" << QString::number(status, 16);
        } else {
            qDebug() << "✓ Shadow FBO #" << i << " is complete";
        }
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
}
void OpenGLWidget::createShadowMapResourcesClaudio()
{
    // 1. Create the depth shader (same as before)
    depthShaderProgram = new QOpenGLShaderProgram(this);
    const char* depthVertexShader = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        uniform mat4 lightSpaceMatrix;
        uniform mat4 model;
        void main() {
            gl_Position = lightSpaceMatrix * model * vec4(aPos, 1.0);
        }
    )";
    const char* depthFragmentShader = R"(
        #version 330 core
        void main() {
            // Depth is automatically written
        }
    )";
    depthShaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex, depthVertexShader);
    depthShaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment, depthFragmentShader);

    if (!depthShaderProgram->link()) {
        qDebug() << "❌ Depth shader link error:" << depthShaderProgram->log();
        return;
    }
    qDebug() << "✓ Depth shader compiled";

    // 2. Create depth texture
    glGenTextures(1, &shadowDepthTexture);
    glBindTexture(GL_TEXTURE_2D, shadowDepthTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24,
                 SHADOW_WIDTH, SHADOW_HEIGHT, 0,
                 GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

    GLfloat borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    qDebug() << "✓ Shadow depth texture created";

    // 3. Create framebuffer
    glGenFramebuffers(1, &shadowFBOHandle);
    glBindFramebuffer(GL_FRAMEBUFFER, shadowFBOHandle);

    // Attach depth texture
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                          GL_TEXTURE_2D, shadowDepthTexture, 0);

    // Tell OpenGL we're not rendering any color data
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    // 4. Check if framebuffer is complete
    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        qDebug() << "❌ Shadow framebuffer NOT complete! Status:" << QString::number(status, 16);
    } else {
        qDebug() << "✓ Shadow framebuffer is complete";
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
}


void OpenGLWidget::createShadowMapResources5()
{
    // 1. Create the depth shader
    depthShaderProgram = new QOpenGLShaderProgram(this);
    const char* depthVertexShader = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        uniform mat4 lightSpaceMatrix;
        uniform mat4 model;
        void main() {
            gl_Position = lightSpaceMatrix * model * vec4(aPos, 1.0);
        }
    )";
    const char* depthFragmentShader = R"(
        #version 330 core
        void main() {
            // Depth is automatically written
        }
    )";
    depthShaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex, depthVertexShader);
    depthShaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment, depthFragmentShader);
    if (!depthShaderProgram->link()) {
        qDebug() << "Depth shader link error:" << depthShaderProgram->log();
    }

    // 2. Create FBO with BOTH color and depth (QOpenGLFramebufferObject quirk)
    QOpenGLFramebufferObjectFormat format;
    format.setAttachment(QOpenGLFramebufferObject::CombinedDepthStencil);
    format.setTextureTarget(GL_TEXTURE_2D);
    format.setInternalTextureFormat(GL_RGBA8); // We need a color attachment even though we won't use it

    shadowFBO = new QOpenGLFramebufferObject(SHADOW_WIDTH, SHADOW_HEIGHT, format);

    if (!shadowFBO->isValid()) {
        qDebug() << "ERROR: Shadow FBO is not valid!";
    }

    // 3. Create a separate depth texture manually
    glGenTextures(1, &shadowDepthTexture);
    glBindTexture(GL_TEXTURE_2D, shadowDepthTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT32F,
                 SHADOW_WIDTH, SHADOW_HEIGHT, 0,
                 GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    GLfloat borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    // For hardware PCF
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);

    // 4. Attach the depth texture to the FBO
    glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO->handle());
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, shadowDepthTexture, 0);

    // Check FBO completeness
    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        qDebug() << "ERROR: Shadow framebuffer is not complete! Status:" << status;
    } else {
        qDebug() << "✓ Shadow framebuffer is complete";
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
}


// ===== In openglwidget.cpp, REWRITE createShadowMapResources() =====

void OpenGLWidget::createShadowMapResources2()
{
    // --- Depth shader creation is the same ---
    depthShaderProgram = new QOpenGLShaderProgram(this);
    // ... (addShaderFromSourceCode, link, etc. as you have it) ...
    if (!depthShaderProgram->link()) { /* ... error check ... */ }

    // --- Create resources for EACH light in a loop ---
    for (int i = 0; i < NUM_SHADOW_CASTING_LIGHTS; ++i) {
        // 1. Create a depth texture for this light
        glGenTextures(1, &shadowDepthTexture);
        glBindTexture(GL_TEXTURE_2D, shadowDepthTexture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24,
                     SHADOW_WIDTH, SHADOW_HEIGHT, 0,
                     GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
        GLfloat borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

        // 2. Create a framebuffer for this light
        glGenFramebuffers(1, &shadowFBOHandle);
        glBindFramebuffer(GL_FRAMEBUFFER, shadowFBOHandle);

        // 3. Attach the depth texture to the framebuffer
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                              GL_TEXTURE_2D, shadowDepthTexture, 0);
        glDrawBuffer(GL_NONE);
        glReadBuffer(GL_NONE);

        // 4. Check if it's complete
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            qDebug() << "❌ Shadow FBO #" << i << " is NOT complete!";
        } else {
            qDebug() << "✓ Shadow FBO #" << i << " is complete.";
        }
    }

    // Unbind everything to be safe
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);

    // Also initialize the matrix vector
    //lightSpaceMatrices.resize(NUM_SHADOW_CASTING_LIGHTS);
}

void OpenGLWidget::createShadowMapResources3()
{
    // 1. Create the depth shader (same as before)
    depthShaderProgram = new QOpenGLShaderProgram(this);
    const char* depthVertexShader = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        uniform mat4 lightSpaceMatrix;
        uniform mat4 model;
        void main() {
            gl_Position = lightSpaceMatrix * model * vec4(aPos, 1.0);
        }
    )";
    const char* depthFragmentShader = R"(
        #version 330 core
        void main() {
            // Depth is automatically written
        }
    )";
    depthShaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex, depthVertexShader);
    depthShaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment, depthFragmentShader);

    if (!depthShaderProgram->link()) {
        qDebug() << "❌ Depth shader link error:" << depthShaderProgram->log();
        return;
    }
    qDebug() << "✓ Depth shader compiled";


    // --- Create resources for EACH light ---
        for (int i = 0; i < NUM_SHADOW_CASTING_LIGHTS; ++i) {
            QOpenGLFramebufferObjectFormat format;
            format.setAttachment(QOpenGLFramebufferObject::Depth);
            format.setTextureTarget(GL_TEXTURE_2D);
            format.setInternalTextureFormat(GL_DEPTH_COMPONENT32F);
            QOpenGLFramebufferObject* fbo = new QOpenGLFramebufferObject(SHADOW_WIDTH, SHADOW_HEIGHT, format);
            shadowFBOs.append(fbo);

            // Set texture parameters on the FBO's texture ID
            glBindTexture(GL_TEXTURE_2D, fbo->texture());
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);


    // 2. Create depth texture
  //  glGenTextures(1, &shadowDepthTexture);
    //glBindTexture(GL_TEXTURE_2D, shadowDepthTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24,
                 SHADOW_WIDTH, SHADOW_HEIGHT, 0,
                 GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

    GLfloat borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
}
                glBindTexture(GL_TEXTURE_2D, 0);
    qDebug() << "✓ Shadow depth texture created";

    // 3. Create framebuffer
    glGenFramebuffers(1, &shadowFBOHandle);
    glBindFramebuffer(GL_FRAMEBUFFER, shadowFBOHandle);

    // Attach depth texture
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                          GL_TEXTURE_2D, shadowDepthTexture, 0);

    // Tell OpenGL we're not rendering any color data
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    // 4. Check if framebuffer is complete
    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        qDebug() << "❌ Shadow framebuffer NOT complete! Status:" << QString::number(status, 16);
    } else {
        qDebug() << "✓ Shadow framebuffer is complete";
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

/*
void OpenGLWidget::createShadowMapResources()
{
    // 1. --- The Depth Shader ---
    // This shader's only job is to transform vertices and record their depth.
    depthShaderProgram = new QOpenGLShaderProgram(this);
    const char* depthVertexShader = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        uniform mat4 lightSpaceMatrix;
        uniform mat4 model;
        void main() {
            gl_Position = lightSpaceMatrix * model * vec4(aPos, 1.0);
        }
    )";
    const char* depthFragmentShader = R"(
        #version 330 core
        // An empty fragment shader is all we need.
        // The GPU automatically writes the depth value.
        void main() {}
    )";
    depthShaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex, depthVertexShader);
    depthShaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment, depthFragmentShader);
    depthShaderProgram->link();

    // 2. --- The Framebuffer Object (FBO) ---
    QOpenGLFramebufferObjectFormat format;
    format.setAttachment(QOpenGLFramebufferObject::Depth); // We only need a depth buffer
    format.setTextureTarget(GL_TEXTURE_2D);
    format.setInternalTextureFormat(GL_DEPTH_COMPONENT32F); // High precision depth
    shadowFBO = new QOpenGLFramebufferObject(SHADOW_WIDTH, SHADOW_HEIGHT, format);

    glBindTexture(GL_TEXTURE_2D, shadowFBO->texture());
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
      GLfloat borderColor[] = { 1.0, 1.0, 1.0, 1.0 };
      glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
      glBindTexture(GL_TEXTURE_2D, 0);
}
*/


void OpenGLWidget::paintGL()
{
    switch (currentState) {
    case STATE_GALLERY:
           {
               // Set a "sky" color for the background
               glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
               glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

               // Bind the gallery's dedicated shader
               galleryShaderProgram->bind();
               updateMatrices(); // Ensures our first-person view matrix is calculated

               // Pass matrices to the shader
               galleryShaderProgram->setUniformValue("projection", projectionMatrix);
               galleryShaderProgram->setUniformValue("view", viewMatrix);

               // The floor model matrix is just an identity matrix (no rotation or scaling)
               QMatrix4x4 floorModelMatrix;
               floorModelMatrix.setToIdentity();
               galleryShaderProgram->setUniformValue("model", floorModelMatrix);

               // Bind the floor texture
               glActiveTexture(GL_TEXTURE0);
               floorTexture->bind();
               galleryShaderProgram->setUniformValue("floorTexture", 0);

               // Draw the floor quad
               galleryVao.bind();
               // We use GL_TRIANGLE_STRIP to draw a quad with 4 vertices
               glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
               galleryVao.release();

               /*
               // --- NEW: Draw the Frames ---
                           frameTexture->bind(); // Bind the texture once for all frames
                           frameVao.bind();      // Bind the VAO once for all frames

                           for (const GalleryFrame& frame : galleryFrames) {
                               // Create a unique model matrix for this frame
                               QMatrix4x4 frameModelMatrix;
                               frameModelMatrix.translate(frame.position);
                               frameModelMatrix.rotate(frame.yaw, 0.0f, 1.0f, 0.0f); // Rotate around Y-axis

                               // Send this frame's model matrix to the shader
                               galleryShaderProgram->setUniformValue("model", frameModelMatrix);

                               // Draw the frame quad
                               glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
                           }

                           frameVao.release();
*/
               // --- NEW LOGIC: Draw the Frames using the Texture Cache ---
              // frameTexture->bind(); // Bind the texture once for all frames

                               frameVao.bind();
                               for (const GalleryFrame& frame : galleryFrames) {
                                   // 1. Get the correct, pre-loaded texture from our cache
                                   QOpenGLTexture* texture_for_this_frame = m_frameTextures.value(frame.texturePath);
//qDebug()<< frame.texturePath;
                                   // 2. Bind this frame's specific texture
                                   if (texture_for_this_frame) {
                                       texture_for_this_frame->bind();
                                       // The gallery shader has a uniform named "floorTexture". We will reuse it
                                       // to send the frame's texture, since we only draw one at a time.
                                       galleryShaderProgram->setUniformValue("floorTexture", 0);
                                   }

                                   // 3. Set up the model matrix and draw (as you had it before)
                                   QMatrix4x4 frameModelMatrix;
                                   frameModelMatrix.translate(frame.position);
                                   frameModelMatrix.rotate(frame.yaw, 0.0f, 1.0f, 0.0f);
                                   galleryShaderProgram->setUniformValue("model", frameModelMatrix);

                                   glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
                               }
                               frameVao.release();
                               // --- END of new frame logic ---

               galleryShaderProgram->release();
               break;
           }
        // ===== In openglwidget.cpp, REWRITE the STATE_EXHIBIT case in paintGL() =====

        // ===== In openglwidget.cpp, the FINAL and CORRECT STATE_EXHIBIT case =====

    case STATE_EXHIBIT:
    {
        updateMatrices();

        // ====================================================================
        // OPTIONAL: FEEDBACK MODE
        // ====================================================================
        if (feedbackMode) {
            if (!feedbackFBO || feedbackFBO->size() != size()) {
                delete feedbackFBO;
                feedbackFBO = new QOpenGLFramebufferObject(size(), QOpenGLFramebufferObject::Depth);
            }
            feedbackFBO->bind();
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            renderBackground();
            shaderProgram->bind();
            renderScene(viewMatrix, projectionMatrix);
            shaderProgram->release();
            feedbackFBO->release();

            QImage captured = feedbackFBO->toImage();
            delete feedbackTexture;
            feedbackTexture = new QOpenGLTexture(captured.mirrored());
            feedbackTexture->setMinificationFilter(QOpenGLTexture::Linear);
            feedbackTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        }
        // In the STATE_EXHIBIT case, replace the shadow rendering section:

        // ====================================================================
        // PASS 1: RENDER SHADOW MAPS FOR ALL LIGHTS
        // ====================================================================
        glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
        depthShaderProgram->bind();
        glCullFace(GL_FRONT);

        // Array of light positions
        QVector3D lightPositions[] = {light1Pos, light2Pos, light3Pos};
        bool lightOnStates[] = {light1On, light2On, light3On};

        for (int i = 0; i < 3; ++i) {
            // Skip if light is off
            if (!lightOnStates[i]) continue;
                    QMatrix4x4 lightProjection;
            const float nearPlane = 1.0f;
                                                const float farPlane = 200.0f; // Give it plenty of room
                                                lightProjection.perspective(120.0f, 1.0f, nearPlane, farPlane); // 90-degree FOV, 1:1 aspect ratio


            // Calculate light space matrix for this light
//            QMatrix4x4 lightProjection;
  //          lightProjection.ortho(-orthoSize, orthoSize, -orthoSize, orthoSize, 1.0f, 50.0f);

            QMatrix4x4 lightView;
            QVector3D lightTarget(0.0f, 0.0f, 0.0f);
            QVector3D up(0.0f, 1.0f, 0.0f);

            // Handle vertical light direction
            if (qAbs(lightPositions[i].x()) < 0.01f && qAbs(lightPositions[i].z()) < 0.01f) {
                up = QVector3D(1.0f, 0.0f, 0.0f);
            }

            lightView.lookAt(lightPositions[i], lightTarget, up);
            lightSpaceMatrices[i] = lightProjection * lightView;

            // Bind this light's FBO
            glBindFramebuffer(GL_FRAMEBUFFER, shadowFBOHandles[i]);
            glClear(GL_DEPTH_BUFFER_BIT);

            // Set uniforms and render from this light's perspective
            depthShaderProgram->setUniformValue("lightSpaceMatrix", lightSpaceMatrices[i]);
            depthShaderProgram->setUniformValue("model", modelMatrix);

            vao.bind();
            glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, nullptr);
            vao.release();
        }

        glCullFace(GL_BACK);
        depthShaderProgram->release();
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        // ====================================================================
        // PASS 1: RENDER SHADOW MAP
        // ====================================================================
/*
        // Calculate light space matrix
        QMatrix4x4 lightProjection;

        //const float nearPlane = 1.0f;
          //                          const float farPlane = 200.0f; // Give it plenty of room
            //                        lightProjection.perspective(120.0f, 1.0f, nearPlane, farPlane); // 90-degree FOV, 1:1 aspect ratio


        float orthoSize = 15.0f; // Adjust this to encompass your scene
        lightProjection.ortho(-orthoSize, orthoSize, -orthoSize, orthoSize, 1.0f, 50.0f);

        QMatrix4x4 lightView;
        QVector3D lightTarget(0.0f, 0.0f, 0.0f);
        QVector3D up(0.0f, 1.0f, 0.0f);

        // Handle vertical light direction
        if (qAbs(light1Pos.x()) < 0.01f && qAbs(light1Pos.z()) < 0.01f) {
            up = QVector3D(1.0f, 0.0f, 0.0f);
        }

        lightView.lookAt(light1Pos, lightTarget, up);
        lightSpaceMatrix = lightProjection * lightView;

        glBindFramebuffer(GL_FRAMEBUFFER, shadowFBOHandle);  // CHANGED
            glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
            glClear(GL_DEPTH_BUFFER_BIT);

            // Render object from light's perspective

        depthShaderProgram->bind();
        depthShaderProgram->setUniformValue("lightSpaceMatrix", lightSpaceMatrix);
        depthShaderProgram->setUniformValue("model", modelMatrix);

        vao.bind();
        glCullFace(GL_FRONT); // Reduce shadow acne
        glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, nullptr);
        glCullFace(GL_BACK);
        vao.release();

        depthShaderProgram->release();
        glBindFramebuffer(GL_FRAMEBUFFER, 0);  // CHANGED
*/
        // After shadowFBO->release() in the shadow pass
//        std::vector<float> depthValues(16);
  //      glBindTexture(GL_TEXTURE_2D, shadowDepthTexture);
    //    glGetTexImage(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, GL_FLOAT, depthValues.data());
      //  qDebug() << "Sample depth values:"
        //         << depthValues[0] << depthValues[1] << depthValues[2] << depthValues[3];
        //glBindTexture(GL_TEXTURE_2D, 0);



        // ====================================================================
        // PASS 2: RENDER FINAL SCENE
        // ====================================================================

        glViewport(0, 0, width(), height());
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Render background
        renderBackground();

        // Render floor with shadows
        shaderProgram->bind();

        //shaderProgram->setUniformValue("lightSpaceMatrix", lightSpaceMatrix);

        //glActiveTexture(GL_TEXTURE3);
        //glBindTexture(GL_TEXTURE_2D, shadowDepthTexture);  // <-- CHANGED

        //glBindTexture(GL_TEXTURE_2D, shadowFBO->texture());
       // shaderProgram->setUniformValue("shadowMap", 3);

        // Floor
        QMatrix4x4 floorModel;
        floorModel.setToIdentity();
        floorModel.translate(0.0f, -4.0f, 0.0f);
        shaderProgram->setUniformValue("model", floorModel);
        shaderProgram->setUniformValue("view", viewMatrix);
        shaderProgram->setUniformValue("projection", projectionMatrix);
        shaderProgram->setUniformValue("viewPos", cameraPos);

        // Floor material
        shaderProgram->setUniformValue("materialAmbient", QVector3D(0.1f, 0.1f, 0.1f));
        shaderProgram->setUniformValue("materialDiffuse", QVector3D(0.7f, 0.7f, 0.7f));
        shaderProgram->setUniformValue("materialSpecular", QVector3D(0.2f, 0.2f, 0.2f));
        shaderProgram->setUniformValue("materialShininess", 32.0f);

        // Lights
        shaderProgram->setUniformValue("light1Pos", light1Pos);
        shaderProgram->setUniformValue("light1Color", light1Color*generalLightIntensity);
        shaderProgram->setUniformValue("light1On", light1On);
        shaderProgram->setUniformValue("light2Pos", light2Pos);
        shaderProgram->setUniformValue("light2Color", light2Color*light2Intensity);
        shaderProgram->setUniformValue("light2On", light2On);
        shaderProgram->setUniformValue("light3Pos", light3Pos);
        shaderProgram->setUniformValue("light3Color", light3Color*light3Intensity);
        shaderProgram->setUniformValue("light3On", light3On);

        shaderProgram->setUniformValue("time", (float)tick);
        // Texture flags
        shaderProgram->setUniformValue("useBumpMapping", false);
        shaderProgram->setUniformValue("useEnvMapping", false);
        shaderProgram->setUniformValue("useUVTexture", false);

        // Draw floor
        glActiveTexture(GL_TEXTURE0);
        floorTexture->bind();
        phongFloorVao.bind();
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        phongFloorVao.release();
                renderScene(viewMatrix, projectionMatrix);
        // Render main object with shadows
        renderScene(viewMatrix, projectionMatrix);

        shaderProgram->release();

        break;
    }

        /*
    case STATE_EXHIBIT:
    {
        // --- NEW: Render the Diorama Floor ---
                   // We do this BEFORE the main scene render.
                   galleryShaderProgram->bind();
                   updateMatrices(); // Ensures the orbital view matrix is up-to-date

                   // Pass matrices to the gallery shader
                   galleryShaderProgram->setUniformValue("projection", projectionMatrix);
                   galleryShaderProgram->setUniformValue("view", viewMatrix);

                   // The floor's position is fixed at the origin.
                   QMatrix4x4 floorModelMatrix;
                   floorModelMatrix.setToIdentity();
                   galleryShaderProgram->setUniformValue("model", floorModelMatrix);

                   // Bind the floor texture
                   glActiveTexture(GL_TEXTURE0);
                   floorTexture->bind();
                   galleryShaderProgram->setUniformValue("floorTexture", 0);

                   // Draw the floor quad
                   galleryVao.bind();
                   glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
                   galleryVao.release(); // Unbind before we proceed

                   galleryShaderProgram->release();
                   // --- End of Diorama Floor Render ---

    // If feedback mode, render to FBO first
    if (feedbackMode) {
        if (!feedbackFBO || feedbackFBO->size() != size()) {
            delete feedbackFBO;
            delete feedbackTexture;

            feedbackFBO = new QOpenGLFramebufferObject(size(), QOpenGLFramebufferObject::Depth);
            feedbackTexture = new QOpenGLTexture(QOpenGLTexture::Target2D);
            feedbackTexture->setSize(width(), height());
            feedbackTexture->setFormat(QOpenGLTexture::RGBA8_UNorm);
            feedbackTexture->allocateStorage();
            feedbackTexture->setMinificationFilter(QOpenGLTexture::Linear);
            feedbackTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        }

        feedbackFBO->bind();
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        renderBackground();
        // 4. Render the Diorama Floor on top of the background
                   galleryShaderProgram->bind();
                   updateMatrices();
                   galleryShaderProgram->setUniformValue("projection", projectionMatrix);
                   galleryShaderProgram->setUniformValue("view", viewMatrix);
                   QMatrix4x4 floorModelMatrix;
                   floorModelMatrix.setToIdentity();
                   galleryShaderProgram->setUniformValue("model", floorModelMatrix);
                   glActiveTexture(GL_TEXTURE0);
                   floorTexture->bind();
                   galleryShaderProgram->setUniformValue("floorTexture", 0);
                   galleryVao.bind();
                   glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
                   galleryVao.release();
                   galleryShaderProgram->release();
        renderScene();
        feedbackFBO->release();

        // CONDITIONAL: Use image scaling or UV scaling
        if (useImageScaling) {
            // OLD METHOD: Scale the actual image (pixelates)
            QImage captured = feedbackFBO->toImage();

            QTransform transform;
            transform.scale(feedbackScale, feedbackScale);

            QImage transformed = captured.transformed(transform, Qt::SmoothTransformation);

            delete feedbackTexture;
            feedbackTexture = new QOpenGLTexture(transformed.mirrored());
            feedbackTexture->setMinificationFilter(QOpenGLTexture::Linear);
            feedbackTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        } else {
            // NEW METHOD: Just copy FBO to texture, scaling happens in shader via UVs
            QImage captured = feedbackFBO->toImage();

            delete feedbackTexture;
            feedbackTexture = new QOpenGLTexture(captured.mirrored());
            feedbackTexture->setMinificationFilter(QOpenGLTexture::Linear);
            feedbackTexture->setMagnificationFilter(QOpenGLTexture::Linear);

            // Update UV scale based on feedbackScale
            // feedbackScale > 1.0 = zoom in (smaller UV range)
            // feedbackScale < 1.0 = zoom out (larger UV range)
            feedbackUVScale = feedbackScale;
        }
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    renderBackground();
    renderScene();
                break;}
    */
    }
}


/*
void OpenGLWidget::paintGL()
{
    // If feedback mode, render to FBO first
    if (feedbackMode) {
        if (!feedbackFBO || feedbackFBO->size() != size()) {
            delete feedbackFBO;
            delete feedbackTexture;

            feedbackFBO = new QOpenGLFramebufferObject(size(), QOpenGLFramebufferObject::Depth);
            feedbackTexture = new QOpenGLTexture(QOpenGLTexture::Target2D);
            feedbackTexture->setSize(width(), height());
            feedbackTexture->setFormat(QOpenGLTexture::RGBA8_UNorm);
            feedbackTexture->allocateStorage();
            feedbackTexture->setMinificationFilter(QOpenGLTexture::Linear);
            feedbackTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        }

        feedbackFBO->bind();
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        renderBackground();
        renderScene();
        feedbackFBO->release();

        QImage captured = feedbackFBO->toImage();
        if (capturingFrames) {
                   QString filename = QString("frames/frame_%1.png").arg(frameCaptureCount++, 5, 10, QChar('0'));
                   QDir dir(QCoreApplication::applicationDirPath());
                   QString absolute_file_path = dir.absoluteFilePath(filename);
                           qDebug() << "full directions::" << absolute_file_path;

                   // Ensure the 'frames' directory exists, or create it
                   QDir().mkpath("frames");
                   if (captured.save(filename)) {
                       qDebug() << "Saved frame:" << filename;

                   } else {
                       qWarning() << "Failed to save frame:" << filename;
                   }
               }
        QTransform transform;
        transform.scale(feedbackScale, feedbackScale);

        QImage transformed = captured.transformed(transform, Qt::SmoothTransformation);

        delete feedbackTexture;
        feedbackTexture = new QOpenGLTexture(transformed.mirrored());
        feedbackTexture->setMinificationFilter(QOpenGLTexture::Linear);
        feedbackTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    renderBackground();
    renderScene();
}
*/
/*
void OpenGLWidget::paintGL()
{
    // If feedback mode, render to FBO first
    if (feedbackMode) {
        if (!feedbackFBO || feedbackFBO->size() != size()) {
            delete feedbackFBO;
            delete feedbackTexture;

            feedbackFBO = new QOpenGLFramebufferObject(size(), QOpenGLFramebufferObject::Depth);
            feedbackTexture = new QOpenGLTexture(QOpenGLTexture::Target2D);
            feedbackTexture->setSize(width(), height());
            feedbackTexture->setFormat(QOpenGLTexture::RGBA8_UNorm);
            feedbackTexture->allocateStorage();
            feedbackTexture->setMinificationFilter(QOpenGLTexture::Linear);
            feedbackTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        }

        feedbackFBO->bind();
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        renderBackground();
        renderScene();
        feedbackFBO->release();

        QImage captured = feedbackFBO->toImage();

        QTransform transform;
        //transform.translate(captured.width() / 2.0, captured.height() / 2.0);
        //transform.rotate(feedbackRotation * tick);
        transform.scale(feedbackScale, feedbackScale);
        //transform.translate(-captured.width() / 1.0, -captured.height() / 1.0);

        QImage transformed = captured.transformed(transform, Qt::SmoothTransformation);

        delete feedbackTexture;
        feedbackTexture = new QOpenGLTexture(transformed.mirrored());
        feedbackTexture->setMinificationFilter(QOpenGLTexture::Linear);
        feedbackTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    renderBackground();
    renderScene();
}
*/
// ===== In openglwidget.cpp, add this new function =====

void OpenGLWidget::loadFrameTextures()
{
    qDebug() << "Loading frame textures...";

    // Load textures for all frames
    for (const GalleryFrame& frame : galleryFrames) {
        if (frame.texturePath.isEmpty()) {
            qDebug() << "⚠️ WARNING: Frame has empty texture path!";
            continue;
        }

        if (!m_frameTextures.contains(frame.texturePath)) {
            QImage img(frame.texturePath);
            if (img.isNull()) {
                qDebug() << "❌ FAILED to load:" << frame.texturePath;
                continue;
            }

            QOpenGLTexture* tex = new QOpenGLTexture(img.mirrored());
            tex->setMinificationFilter(QOpenGLTexture::Linear);
            tex->setMagnificationFilter(QOpenGLTexture::Linear);
            tex->setWrapMode(QOpenGLTexture::ClampToEdge);

            m_frameTextures.insert(frame.texturePath, tex);
            qDebug() << " ✓ Cached frame texture:" << frame.texturePath;
        }
    }

    qDebug() << "Total textures in cache:" << m_frameTextures.size();
}
/*
void OpenGLWidget::loadFrameTextures()
{
    qDebug() << "Loading frame textures...";

    // This is the list of images for your 8 main gallery frames.

    // --- Pre-load all unique textures into the cache ---
    for (const GalleryFrame& frame : galleryFrames) {
        if (!m_frameTextures.contains(frame.texturePath)) {
            QOpenGLTexture* tex = new QOpenGLTexture(QImage(frame.texturePath).mirrored());
            tex->setMinificationFilter(QOpenGLTexture::Linear);
            tex->setMagnificationFilter(QOpenGLTexture::Linear);
            m_frameTextures.insert(frame.texturePath, tex);
            qDebug() << " ✓ Cached frame texture:" << frame.texturePath;
        }
    }
}
*/

void OpenGLWidget::createGalleryGeometry()
{
    // ===== TEXTURED FLOOR (for gallery mode) =====
    float galleryFloorVertices[] = {
        // positions          // texture Coords
        -50.0f, 0.0f,  50.0f,   0.0f, 25.0f,
         50.0f, 0.0f,  50.0f,  25.0f, 25.0f,
        -50.0f, 0.0f, -50.0f,   0.0f,  0.0f,
         50.0f, 0.0f, -50.0f,  25.0f,  0.0f,
    };

    galleryVao.create();
    galleryVao.bind();
    galleryVbo.create();
    galleryVbo.bind();
    galleryVbo.allocate(galleryFloorVertices, sizeof(galleryFloorVertices));

    // Position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // TexCoords
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    galleryVao.release();

    // ===== PHONG FLOOR (for exhibit mode - with normals) =====
    float phongFloorVertices[] = {
        // positions          // normals
        -50.0f, 0.0f,  50.0f,  0.0f, 1.0f, 0.0f,
         50.0f, 0.0f,  50.0f,  0.0f, 1.0f, 0.0f,
        -50.0f, 0.0f, -50.0f,  0.0f, 1.0f, 0.0f,
         50.0f, 0.0f, -50.0f,  0.0f, 1.0f, 0.0f,
    };

    phongFloorVao.create();
    phongFloorVao.bind();
    phongFloorVbo.create();
    phongFloorVbo.bind();
    phongFloorVbo.allocate(phongFloorVertices, sizeof(phongFloorVertices));

    // Position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    phongFloorVao.release();

    // ===== FRAMES =====
    float frameVertices[] = {
        // positions         // texture Coords
        -10.0f, 20.0f, 0.0f,   0.0f, 1.0f,
        -10.0f,  0.0f, 0.0f,   0.0f, 0.0f,
        10.0f, 20.0f, 0.0f,   1.0f, 1.0f,
         10.0f,  0.0f, 0.0f,   1.0f, 0.0f
    };

    frameVao.create();
    frameVao.bind();
    frameVbo.create();
    frameVbo.bind();
    frameVbo.allocate(frameVertices, sizeof(frameVertices));

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    frameVao.release();

    // ===== SHADERS =====
    galleryShaderProgram = new QOpenGLShaderProgram(this);
    const char* galleryVertexShader = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        layout (location = 1) in vec2 aTexCoords;
        out vec2 TexCoords;
        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;
        void main() {
            gl_Position = projection * view * model * vec4(aPos, 1.0);
            TexCoords = aTexCoords;
        }
    )";
    const char* galleryFragmentShader = R"(
        #version 330 core
        out vec4 FragColor;
        in vec2 TexCoords;
        uniform sampler2D floorTexture;
        void main() {
            FragColor = texture(floorTexture, TexCoords);
        }
    )";
    galleryShaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex, galleryVertexShader);
    galleryShaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment, galleryFragmentShader);
    galleryShaderProgram->link();

    // ===== TEXTURES =====
    floorTexture = new QOpenGLTexture(QImage("./texturs/bump3.jpg").mirrored());
    floorTexture->setWrapMode(QOpenGLTexture::Repeat);
    floorTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    floorTexture->setMagnificationFilter(QOpenGLTexture::Linear);

    frameTexture = new QOpenGLTexture(QImage("./texturs/genesis.jpg").mirrored());
    frameTexture->setWrapMode(QOpenGLTexture::ClampToEdge);
    frameTexture->setMinificationFilter(QOpenGLTexture::Linear);

}
/*
void OpenGLWidget::createGalleryGeometry()
{

    // 4. --- Create and Compile the Gallery Shader ---
    galleryShaderProgram = new QOpenGLShaderProgram(this);
    const char* galleryVertexShader = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        layout (location = 1) in vec2 aTexCoords;
        out vec2 TexCoords;
        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;
        void main() {
            gl_Position = projection * view * model * vec4(aPos, 1.0);
            TexCoords = aTexCoords;
        }
    )";
    const char* galleryFragmentShader = R"(
        #version 330 core
        out vec4 FragColor;
        in vec2 TexCoords;
        uniform sampler2D floorTexture;
        void main() {
            FragColor = texture(floorTexture, TexCoords);
        }
    )";

    galleryShaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex, galleryVertexShader);
    galleryShaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment, galleryFragmentShader);
    galleryShaderProgram->link();

    // Floor with normals (all pointing up)
     float floorVertices[] = {
         // positions          // normals           // UVs (optional, not used by phong shader)
         -50.0f, 0.0f,  50.0f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
          50.0f, 0.0f,  50.0f,  0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
         -50.0f, 0.0f, -50.0f,  0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
          50.0f, 0.0f, -50.0f,  0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
     };

     galleryVao.create();
     galleryVao.bind();

     galleryVbo.create();
     galleryVbo.bind();
     galleryVbo.allocate(floorVertices, sizeof(floorVertices));

     // Position attribute (location 0)
     glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
     glEnableVertexAttribArray(0);
     // Normal attribute (location 1)
     glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
     glEnableVertexAttribArray(1);

glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(7    * sizeof(float)));
     glEnableVertexAttribArray(1);

     galleryVao.release();

    float frameVertices[] = {
            // positions         // texture Coords
            -5.0f, 10.0f, 0.0f,   0.0f, 1.0f,
            -5.0f,  0.0f, 0.0f,   0.0f, 0.0f,
             5.0f, 10.0f, 0.0f,   1.0f, 1.0f,
             5.0f,  0.0f, 0.0f,   1.0f, 0.0f
        };

        frameVao.create();
        frameVao.bind();

        frameVbo.create();
        frameVbo.bind();
        frameVbo.allocate(frameVertices, sizeof(frameVertices));

        // Position attribute
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // Texture Coordinate attribute
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        frameVao.release();

    // 5. --- Load the Floor Texture ---
    // We can reuse an existing image file for this.
    floorTexture = new QOpenGLTexture(QImage("./texturs/bump3.jpg").mirrored());
    floorTexture->setWrapMode(QOpenGLTexture::Repeat);
    floorTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    floorTexture->setMagnificationFilter(QOpenGLTexture::Linear);

    // // NEW: Frame Texture
    // Let's use one of the cool Gemini images you have
    frameTexture = new QOpenGLTexture(QImage("./texturs/genesis.jpg").mirrored());
    frameTexture->setWrapMode(QOpenGLTexture::ClampToEdge);
    frameTexture->setMinificationFilter(QOpenGLTexture::Linear);
}

*/

void OpenGLWidget::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
    projectionMatrix.setToIdentity();
    projectionMatrix.perspective(cfov, (float)w / h, 0.1f, 100.0f);
}
// ===== In openglwidget.cpp, add this new function =====

void OpenGLWidget::keyReleaseEvent(QKeyEvent *event)
{
    // We must check isAutoRepeat() to prevent the flag from being
    // cleared when the OS sends repeat-release events.
    if (currentState == STATE_GALLERY && !event->isAutoRepeat()) {
        switch (event->key()) {
            case Qt::Key_W: m_keyW = false; break;
            case Qt::Key_A: m_keyA = false; break;
            case Qt::Key_S: m_keyS = false; break;
            case Qt::Key_D: m_keyD = false; break;
        }
    }
}
// ===== In openglwidget.cpp, add these new functions =====
// ===== In openglwidget.cpp, add these new functions =====

void OpenGLWidget::enterExhibit(int exhibitIndex)
{
    qDebug() << "Entering Exhibit #" << exhibitIndex;

    // --- First, reset all sophisticated effects to OFF ---
    objectMode = SOLID_COLOR; // Default is basic Phong
    bumpMappingEnabled = false;
    m_usePlasma = false; // Assuming you have added this bool to your .h file

    // --- Second, curate the exhibit based on its index ---
    // This is where we set the "sophisticated" shader for specific pieces.
    switch (exhibitIndex) {
        case 0: // Bunny
            qDebug() << "Exhibit 0: Bunny with Environment Mapping";
            objectMode = ENVIRONMENT_MAP;
                        qDebug() << "objectMode is now:" << objectMode;  // <-- AND THIS
            break;

        case 1: // Dragon
            qDebug() << "Exhibit 1: Dragon with Bump Mapping";
            bumpMappingEnabled = true;
            bumpStrength = 0.5f; // Give it a nice default strength

            break;

        case 2: // Sphere_Patches
            qDebug() << "Exhibit 2: Sphere with Timed Plasma Shader";
            m_usePlasma = true;
            break;

        // Cases 3, 4, 5, 6, 7 will be "basic sculptures"
        // They will just use the default SOLID_COLOR Phong lighting.
        default:
        objectMode = ENVIRONMENT_MAP;

       // m_usePlasma = true;

        qDebug() << "Exhibit" << exhibitIndex << ": Basic Sculpture";
            break;
    }

    // --- Finally, execute the state change (the existing logic) ---
    activeExhibitIndex = exhibitIndex;
    switchToModelLazy(exhibitIndex % objPaths.size()); // Use modulo to safely wrap around your 5 models
    if (!m_isTourMode) {
           setupCamera();
       }
    currentState = STATE_EXHIBIT;
    setCursor(Qt::ArrowCursor);
    setMouseTracking(false);
    update();
}
void OpenGLWidget::enterExhibit2(int exhibitIndex)
{
    qDebug() << "Entering Exhibit #" << exhibitIndex;
    activeExhibitIndex = exhibitIndex;
    switchToModelLazy(activeExhibitIndex);
    setupCamera();
    currentState = STATE_EXHIBIT;
    setCursor(Qt::ArrowCursor);
    setMouseTracking(false);
    update();
}

void OpenGLWidget::exitExhibit()
{
    qDebug() << "Returning to Gallery.";
    currentState = STATE_GALLERY;
    setCursor(Qt::BlankCursor);
    QCursor::setPos(mapToGlobal(QPoint(width() / 2, height() / 2)));
    setMouseTracking(true);
    update();
}

void OpenGLWidget::startTourStep()
{
    if (!m_isTourMode) return;
    qDebug() << m_tourCurrentWaypoint;
    qDebug() << "\n" <<m_tourPath[m_tourCurrentWaypoint].position;

    // 1. Instantly teleport to the next waypoint

    const TourWaypoint& wp = m_tourPath[m_tourCurrentWaypoint];
      qDebug() << "🚀 Teleporting to waypoint" << m_tourCurrentWaypoint;
      qDebug() << "   Position:" << wp.position;

      cameraPos = wp.position;

      qDebug() << "   Camera now at:" << cameraPos;  // Should match!

    // 2. Instantly look at the target frame
    QVector3D lookDir = (galleryFrames[wp.targetFrameIndex].position - cameraPos).normalized();
    cameraFront = lookDir; // This will be used by updateMatrices
    // 3. Immediately launch the exhibit
    enterExhibit(galleryFrames[wp.targetFrameIndex].exhibitIndex);

    // 4. Set a timer to automatically exit the exhibit
    QTimer::singleShot(2000, this, &OpenGLWidget::exitExhibitAndContinueTour);
}

void OpenGLWidget::exitExhibitAndContinueTour()
{
    if (!m_isTourMode) return;

    // 1. Exit the exhibit and return to gallery state
    exitExhibit();

    // 2. Move to the next waypoint in the path
    m_tourCurrentWaypoint = (m_tourCurrentWaypoint + 1) % m_tourPath.size();

    // 3. Set a short timer to "pause" before the next teleport
    QTimer::singleShot(2000, this, &OpenGLWidget::startTourStep);
}
void OpenGLWidget::keyPressEvent(QKeyEvent *event)
{

    if (currentState == STATE_GALLERY) {
         if (event->key() == Qt::Key_C) {cursed ? cursed = false : cursed = true;                                qDebug() << "curse" << cursed;
}
            float cameraSpeed = 0.5f; // Adjust speed as needed
            if (event->key() == Qt::Key_G) { // G for Guided Tour
                if (!m_isTourMode) {
                    m_isTourMode = true;
                    m_tourCurrentWaypoint = 0;
                    // Start the tour now
                    startTourStep();
                } else {
                    m_isTourMode = false;
                    m_tourTimer->stop();
                }
                qDebug() << "Tour Mode:" << m_isTourMode;
            }
            switch (event->key()) {
                    case Qt::Key_W: m_keyW = true; break;
                    case Qt::Key_A: m_keyA = true; break;
                    case Qt::Key_S: m_keyS = true; break;
                    case Qt::Key_D: m_keyD = true; break;
                }
            if (event->key() == Qt::Key_E) {
                       const float interactionDistance = 6.0f; // How close you need to be
                       for (const GalleryFrame& frame : galleryFrames) {
                           if (cameraPos.distanceToPoint(frame.position) < interactionDistance) {
                               qDebug() << "Entering Exhibit #" << frame.exhibitIndex;

                enterExhibit(frame.exhibitIndex);  // <-- Use your new function!
                               update();
                               return; // Interaction successful, stop processing
                           }
                       }
                       qDebug() << "No frame is close enough to interact with.";
                   }
                   return;
               }


    if (currentState == STATE_EXHIBIT) {
                   // --- NEW: RETURN TO GALLERY LOGIC ---
                   if (event->key() == Qt::Key_Escape) {
                       qDebug() << "Returning to Gallery.";
                       currentState = STATE_GALLERY;

                       // Re-center the cursor and enable mouse look for the gallery
                       setCursor(Qt::BlankCursor);
                       QCursor::setPos(mapToGlobal(QPoint(width() / 2, height() / 2)));
                       setMouseTracking(true);
                       update();
return;

                   }

                   if (event->key() == Qt::Key_Plus) {
                       if (generalLightIntensity<0.9f){
                       qDebug() << "Intenisdad de luz incrementada, ahora es: "<< generalLightIntensity;
                       generalLightIntensity += 0.1f;
                       update();

                       return;
                       }
                       else
                       {
                           qDebug() << "Intenisdad de luz maxima." ;

                           return;
                       }
                   }
                   if (event->key() == Qt::Key_Asterisk) {
                       if (generalLightIntensity>0.3f){
                       qDebug() << "Intenisdad de luz decrecida, ahora es" << generalLightIntensity;
                       generalLightIntensity -= 0.1f;
                       update();

                       return;
                       }
                       else
                       {
                           qDebug() << "Intenisdad de luz minima.";
                           return;
                       }
                   }

                   }





    switch (event->key()){



    case Qt::Key_F1:  // Increase ortho size
        if (light3Intensity<1.0f){
        light3Intensity += 0.01f;
        qDebug() << "light43Intensity:" << light3Intensity;}
        break;

    case Qt::Key_F2:  // Decrease ortho size
        if (light3Intensity>0.0f){
        light3Intensity -= 0.01f;
        qDebug() << "light3Intensity:" << light3Intensity;}
        break;


    case Qt::Key_F3:  // Increase ortho size
        if (light2Intensity<1.0f){
        light2Intensity += 0.01f;
        qDebug() << "light2Intensity:" << light2Intensity;}
        break;

    case Qt::Key_F4:  // Decrease ortho size
        if (light2Intensity>0.0f){
        light2Intensity -= 0.01f;
        qDebug() << "light2Intensity:" << light2Intensity;}
        break;

    case Qt::Key_F6:  // Increase ortho size
        orthoSize += 1.0f;
        qDebug() << "Shadow ortho size:" << orthoSize;
        break;

    case Qt::Key_F5:  // Decrease ortho size
        orthoSize = qMax(5.0f, orthoSize - 1.0f);
        qDebug() << "Shadow ortho size:" << orthoSize;
        break;
    case Qt::Key_F12:
        light1Pos += QVector3D(0.0f, 1.0f, 0.0f);
                break;
    case Qt::Key_F11:
        light1Pos += QVector3D(0.0f, -1.0f, 0.0f);
                break;
    case Qt::Key_F10:
        light1Pos += QVector3D(1.0f, 0.0f, 0.0f);
                break;
    case Qt::Key_F9:
        light1Pos += QVector3D(-1.0f, 0.0f, 0.0f);
                break;
    case Qt::Key_F8:
        light1Pos += QVector3D(0.0f, 0.0f, 1.0f);
                break;
    case Qt::Key_F7:
        light1Pos += QVector3D(0.0f, 0.0f, -1.0f);
                break;

    case Qt::Key_8:  // Scale feedback
            if (useImageScaling) {
                feedbackScale -= 0.01f;
            } else {
                feedbackUVScale -= 0.01f;
                if (feedbackUVScale < 0.1f) feedbackUVScale = 0.1f;
            }
            qDebug() << "Feedback scale:" << (useImageScaling ? feedbackScale : feedbackUVScale);
            break;

        case Qt::Key_7:  // Scale feedback
            if (useImageScaling) {
                feedbackScale += 0.01f;
            } else {
                feedbackUVScale += 0.01f;
                if (feedbackUVScale > 3.0f) feedbackUVScale = 3.0f;
            }
            qDebug() << "Feedback scale:" << (useImageScaling ? feedbackScale : feedbackUVScale);
            break;

        // NEW: UV offset controls (panning)
        case Qt::Key_4:  // Pan up
            feedbackUVOffsetY += 0.01f;
            qDebug() << "UV offset Y:" << feedbackUVOffsetY;
            break;

        case Qt::Key_5:  // Pan down
            feedbackUVOffsetY -= 0.01f;
            qDebug() << "UV offset Y:" << feedbackUVOffsetY;
            break;

        case Qt::Key_U:  // Pan left
            feedbackUVOffsetX -= 0.01f;
            qDebug() << "UV offset X:" << feedbackUVOffsetX;
            break;

        case Qt::Key_Y:  // Pan right
            feedbackUVOffsetX += 0.01f;
            qDebug() << "UV offset X:" << feedbackUVOffsetX;
            break;

        // NEW: Toggle scaling mode
        case Qt::Key_H:
            useImageScaling = !useImageScaling;
            qDebug() << "Feedback scaling mode:" << (useImageScaling ? "IMAGE (pixelated)" : "UV (smooth)");
            break;

        // NEW: Reset UV transforms
        case Qt::Key_Z:
            feedbackUVScale = 1.0f;
            feedbackUVOffsetX = 0.0f;
            feedbackUVOffsetY = 0.0f;
            feedbackScale = 1.01f;
            qDebug() << "Reset feedback transforms";
            break;
         case Qt::Key_S: { // 'S' for Save
           capturingFrames = !capturingFrames;
           qDebug() << "Frame capturing:" << (capturingFrames ? "ON" : "OFF");
           if (capturingFrames) {
               frameCaptureCount = 0; // Reset counter when starting capture
               qDebug() << "Started capturing frames to 'frames/' directory.";
           }
           break;
       }
    case Qt::Key_3:{ // Toggle Light 3
           light3On = !light3On;
           qDebug() << "Light 3:" << (light3On ? "ON" : "OFF");
           break;
       }
       case Qt::Key_X:{ // Toggle Party Mode
           partyModeEngaged = !partyModeEngaged;
           qDebug() << "Party Mode:" << (partyModeEngaged ? "ON" : "OFF");
           if (!partyModeEngaged) {
               // Reset light 3 color when party mode is off
               light3Color = QVector3D(1.0f, 1.0f, 1.0f);
           }
           break;
       }
    case Qt::Key_O:{  // Siguiente objeto
            if (!objPaths.isEmpty()) {
                currentObjIndex = (currentObjIndex + 1) % objPaths.size();
                switchToModelLazy(currentObjIndex);
            }
            break;
    }

    case Qt::Key_P: { // Objeto anterior
            if (!objPaths.isEmpty()) {
                currentObjIndex--;
                if (currentObjIndex < 0) currentObjIndex = objPaths.size() - 1;
                switchToModelLazy(currentObjIndex);
            }
            break;
    }

    case Qt::Key_L: { // Recargar modelo actual (útil para debugging)
            reloadCurrentModel();
            qDebug() << "🔄 Modelo recargado";
            break;
    }

    case Qt::Key_M: {  // Cycle object render mode
        if (objectMode == SOLID_COLOR) objectMode = UV_TEXTURE;
        else if (objectMode == UV_TEXTURE) objectMode = ENVIRONMENT_MAP;
        else objectMode = SOLID_COLOR;

        QString modeName;
        switch(objectMode) {
            case SOLID_COLOR: modeName = "SOLID COLOR (material diffuse)"; break;
            case UV_TEXTURE: modeName = "UV TEXTURE (spherical mapping)"; break;
            case ENVIRONMENT_MAP: modeName = "ENVIRONMENT MAP (reflections)"; break;
        }
        qDebug() << "🎨 Object texture mode:" << modeName;
        qDebug() << "   Current UV texture:" << (currentUVIndex + 1) << "/" << envTextures.size();
        break;
    }
    case Qt::Key_N: {  // Cycle UV texture (when in UV_TEXTURE mode)
        if (!envTextures.isEmpty()) {
            currentUVIndex = (currentUVIndex + 1) % (envTextures.size() + (feedbackMode ? 1 : 0));

            if (currentUVIndex >= envTextures.size()) {
                qDebug() << "UV texture: FEEDBACK";
            } else {
                qDebug() << "UV texture:" << currentUVIndex + 1 << "/" << envTextures.size();
            }
        }
        break;
    }
        case Qt::Key_G: {  // Cycle ambient/environment texture
            if (!envTextures.isEmpty()) {
                currentAmbientIndex = (currentAmbientIndex + 1) % (envTextures.size() + (feedbackMode ? 1 : 0));

                if (currentAmbientIndex >= envTextures.size()) {
                    qDebug() << "Ambient/Environment texture: FEEDBACK";
                } else {
                    qDebug() << "Ambient/Environment texture:" << currentAmbientIndex + 1 << "/" << envTextures.size();
                }
            }
            break;
        }

        case Qt::Key_V: {  // Cycle bump texture
            if (!bumpTextures.isEmpty()) {
                currentBumpIndex = (currentBumpIndex + 1) % (bumpTextures.size() + (feedbackMode ? 1 : 0));

                if (currentBumpIndex >= bumpTextures.size()) {
                    qDebug() << "Bump texture: FEEDBACK";
                } else {
                    qDebug() << "Bump texture:" << currentBumpIndex + 1 << "/" << bumpTextures.size();
                }
            }
            break;
        }



        case Qt::Key_K: {  // Toggle background mode
            backgroundMode = (backgroundMode == SPHERICAL_MAPPING) ? DIRECT_MAPPING : SPHERICAL_MAPPING;
            qDebug() << "Background mode:" << (backgroundMode == SPHERICAL_MAPPING ? "SPHERICAL" : "DIRECT");
            break;
        }



    case Qt::Key_R:{
            modelRotationEnabled = !modelRotationEnabled;
            qDebug() << "Model rotation:" << (modelRotationEnabled ? "ON" : "OFF");
            break;
    }

    case Qt::Key_F:{
            feedbackMode = !feedbackMode;
            qDebug() << "Feedback mode:" << (feedbackMode ? "ON" : "OFF");
            break;
    }

    case Qt::Key_1:{

        light1On= !light1On;
        qDebug() << "Light 1:" << (light1On ? "ON" : "OFF");
        break;
    }
    case Qt::Key_2:{
        light2On = !light2On;
        qDebug() << "Light 2:" << (light2On ? "ON" : "OFF");
        break;
    }
    case Qt::Key_Asterisk:{
        matIndx = (matIndx+1)%3;
        qDebug() << "Material Index:" << matIndx;
        break;
    }
    case Qt::Key_C:{
        if (currentCamera == Camera1) currentCamera = Camera2;
        else if (currentCamera == Camera2) currentCamera = Camera3;
        else currentCamera = Camera1;
        setupCamera();
        qDebug() << "Camera:" << (int)currentCamera + 1;
        break;
    }
    case Qt::Key_B:{
        bumpMappingEnabled = !bumpMappingEnabled;
        qDebug() << "Bump mapping:" << (bumpMappingEnabled ? "ON" : "OFF");
        break;
    }
    case Qt::Key_BracketLeft:{
        bumpStrength = qMax(-20.0f, bumpStrength - 0.1f);
        qDebug() << "Bump strength:" << bumpStrength;
        break;
    }
    case Qt::Key_BracketRight:{
        bumpStrength = qMin(20.0f, bumpStrength + 0.1f);
        qDebug() << "Bump strength:" << bumpStrength;
        break;
    }

    case Qt::Key_Comma:{
        feedbackRotation -= 0.1f;
        qDebug() << "Feedback rotation:" << feedbackRotation;
        break;
    }
    case Qt::Key_Period:{
        feedbackRotation += 0.1f;
        qDebug() << "Feedback rotation:" << feedbackRotation;
        break;
    }
    case Qt::Key_Ampersand:{
        feedbackScale -= 0.1f;
        qDebug() << "Feedback scale:" << feedbackScale;
        break;
    }
    case Qt::Key_Equal:{
        feedbackScale += 0.1f;
        qDebug() << "Feedback scale:" << feedbackScale;
        break;
    }
    case Qt::Key_ParenLeft:{
        drawBackground = !drawBackground;
        qDebug() << "Background:" << (drawBackground ? "ON" : "OFF");
        break;
    }

    // ========== NEW KEYS ==========

    // Toggle feedback texture for different uses






    case Qt::Key_T:{
       // if (event->isAutoRepeat()) break;  // Ignore key repeat
        cameraRotationEnabled = (cameraRotationEnabled +1)%2;
        qDebug() << "camera rotation:" << (cameraRotationEnabled ? "ON" : "OFF");
        break;}
    // Camera latitude controls (up/down)
    case Qt::Key_Up:
        cameraLatitude += 5.0f;
        if (cameraLatitude > 89.0f) cameraLatitude = 89.0f;
        updateCameraFromAngles();
        qDebug() << "Camera latitude:" << cameraLatitude;
        break;
    case Qt::Key_Down:
        cameraLatitude -= 5.0f;
        if (cameraLatitude < -89.0f) cameraLatitude = -89.0f;
        updateCameraFromAngles();
        qDebug() << "Camera latitude:" << cameraLatitude;
        break;

    // Camera longitude controls (left/right)
    case Qt::Key_Left:
        cameraLongitude -= 5.0f;
        updateCameraFromAngles();
        qDebug() << "Camera longitude:" << cameraLongitude;
        break;
    case Qt::Key_Right:
        cameraLongitude += 5.0f;
        updateCameraFromAngles();
        qDebug() << "Camera longitude:" << cameraLongitude;
        break;

    // Camera distance controls
    case Qt::Key_PageUp:
        cameraDistance = qMax(5.0f, cameraDistance - 1.0f);
        updateCameraFromAngles();
        qDebug() << "Camera distance:" << cameraDistance;
        break;
    case Qt::Key_PageDown:
        cameraDistance = qMin(50.0f, cameraDistance + 1.0f);
        updateCameraFromAngles();
        qDebug() << "Camera distance:" << cameraDistance;
        break;

    case Qt::Key_0:
        cfov += 0.2;
        updateCameraFromAngles();
        qDebug() << "fov actual:" << cfov;
        break;

    case Qt::Key_9:
        cfov -= 0.2;
        updateCameraFromAngles();
        qDebug() << "fov actual:" << cfov;
        break;
    }

    update();

};

// NEW: Update camera position based on lat/long/distance
void OpenGLWidget::updateCameraFromAngles()
{
    if (STATE_GALLERY)
    {
        cameraPos.setX(cameraLatitude );
        cameraPos.setY(cameraLongitude);
        cameraPos.setZ(cameraDistance );

    }else{
    float latRad = qDegreesToRadians(cameraLatitude);
    float lonRad = qDegreesToRadians(cameraLongitude);

    cameraPos.setX(cameraDistance * qCos(latRad) * qCos(lonRad));
    cameraPos.setY(cameraDistance * qSin(latRad));
    cameraPos.setZ(cameraDistance * qCos(latRad) * qSin(lonRad));

    cameraTarget = QVector3D(0.0f, 0.0f, 0.0f);

    // Compute up as perpendicular to viewing direction in the latitude plane
    // This is the tangent to the latitude circle
    QVector3D north = QVector3D(
        0,1,0);//-qSin(latRad) * qCos(lonRad),
        //qCos(latRad),
        //-qSin(latRad) * qSin(lonRad)
    //);

    cameraUp = north.normalized();
    }
}
void OpenGLWidget::setupCamera()
{
    switch (currentCamera) {
    case Camera1:
        if (STATE_GALLERY){
            if(m_isTourMode){ // tour
        cameraLatitude = 0.0f;
        cameraLongitude = 15.0f;
        cameraDistance = 0.0f;

        break;
        }
            else{ // gallery
            cameraLatitude = 15.0f;
            cameraLongitude = 30.0f;
            cameraDistance = 0.0f;
            break;
            }}else{// exhibit
            cameraLatitude = 20.0f;
            cameraLongitude = 0.0f;
            cameraDistance = 15.0f;
            break;
        }

    case Camera2:
        cameraLatitude = -20.0f;
        cameraLongitude = 90.0f;
        cameraDistance = 15.0f;
        break;
    case Camera3:
        cameraLatitude = 45.0f;
        cameraLongitude = 135.0f;
        cameraDistance = 17.0f;
        break;
    }
    updateCameraFromAngles();
}
void OpenGLWidget::updateMatrices()
{
    // Model matrix is independent of state (for now)
    modelMatrix.setToIdentity();
    modelMatrix.rotate(rotationAngle, 0.0f, 1.0f, 0.0f);
    light2Pos = modelMatrix * light2Offset;
    light3Pos = modelMatrix * light3Offset;

    // View matrix depends on the current state
    viewMatrix.setToIdentity();
    if (currentState == STATE_GALLERY) {
        // First-person view
        // The "target" is simply the position plus the direction we're looking
        viewMatrix.lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
    }
    else { // STATE_EXHIBIT
        // Orbital view (your original logic)
        viewMatrix.lookAt(cameraPos, cameraTarget, cameraUp);
    }
}
// Función para cambiar de modelo (lazy loading)
void OpenGLWidget::switchToModelLazy(int index) {
    if (index < 0 || index >= objPaths.size()) {
        qDebug() << "❌ Índice de modelo inválido:" << index;
        return;
    }

    currentObjIndex = index;

    // Cargar el archivo OBJ
    if (!loadOBJ(objPaths[index])) {
        qDebug() << "❌ Error cargando modelo" << index;
        return;
    }

    // ===== CENTRAR Y ESCALAR EL MODELO =====
    QVector3D center(0, 0, 0);
    for (const auto& v : vertices) {
        center += v;
    }
    if (vertices.size() > 0) {
        center /= vertices.size();
    }

    // Restar el centro para centrar en origen
    float maxDist = 0;
    for (auto& v : vertices) {
        v -= center;
        maxDist = qMax(maxDist, v.length());
    }

    // Escalar para que quepa en una esfera de radio 5
    if (maxDist > 0) {
        float scale = 5.0f / maxDist;
        for (auto& v : vertices) {
            v *= scale;
        }
        qDebug() << "   🔧 Escalado:" << scale << "x (radio máximo: 5.0)";
    }

    // ===== ACTUALIZAR BUFFERS DE GPU =====
    vao.bind();

    QVector<float> vertexData;
    for (int i = 0; i < vertices.size(); ++i) {
        // Posición
        vertexData.append(vertices[i].x());
        vertexData.append(vertices[i].y());
        vertexData.append(vertices[i].z());
        // Normal
        vertexData.append(normals[i].x());
        vertexData.append(normals[i].y());
        vertexData.append(normals[i].z());
    }

    vbo.bind();
    vbo.allocate(vertexData.constData(), vertexData.size() * sizeof(float));

    ebo.bind();
    ebo.allocate(indices.constData(), indices.size() * sizeof(unsigned int));

    vao.release();

    qDebug() << "   ✨ Modelo cargado en GPU";
    qDebug() << "   🎨 Triángulos a renderizar:" << indices.size() / 3;
}


// Función para recargar el modelo actual (útil para debugging)
void OpenGLWidget::reloadCurrentModel() {
    switchToModelLazy(currentObjIndex);
}

QVector<QVector3D> OpenGLWidget::calcularNormalesVertice() {
    if (normalesCacheValido) return normalesVerticeCache;

    QVector<QVector3D> normalesVertice;
    normalesVertice.resize(verticesCuboide.size());
    normalesVertice.fill(QVector3D(0, 0, 0));

    for (const auto& cara : carasCuboide) {
        QVector3D v0 = verticesCuboide[cara[0]];
        QVector3D v1 = verticesCuboide[cara[1]];
        QVector3D v2 = verticesCuboide[cara[2]];

        QVector3D edge1 = v1 - v0;
        QVector3D edge2 = v2 - v0;
        QVector3D faceNormal = QVector3D::crossProduct(edge1, edge2).normalized();

        normalesVertice[cara[0]] += faceNormal;
        normalesVertice[cara[1]] += faceNormal;
        normalesVertice[cara[2]] += faceNormal;
    }

    for (int i = 0; i < normalesVertice.size(); ++i) {
        if (normalesVertice[i].length() > 0) {
            normalesVertice[i].normalize();
        }
    }

    normalesVerticeCache = normalesVertice;
    normalesCacheValido = true;

    return normalesVertice;
}


// ============================================
// ENHANCED CONTROLS SUMMARY
// ============================================

/*
LIGHTING:
  1 - Toggle Light 1 (white, always on requirement)
  2 - Toggle Light 2 (blue, toggleable requirement)

MATERIALS:
  M - Switch between Material A and Material B

CAMERA PRESETS:
  C - Cycle through Camera 1, 2, 3 (preset positions)

CAMERA MANUAL CONTROLS:
  Arrow Up    - Increase camera latitude (look up)
  Arrow Down  - Decrease camera latitude (look down)
  Arrow Left  - Decrease camera longitude (rotate left)
  Arrow Right - Increase camera longitude (rotate right)
  Page Up     - Move camera closer
  Page Down   - Move camera farther

MODEL CONTROLS:
  R - Toggle model rotation ON/OFF

BUMP MAPPING:
  B - Toggle bump mapping ON/OFF
  V - Cycle through different bump textures
  [ - Decrease bump strength
  ] - Increase bump strength

ENVIRONMENT MAPPING:
  E - Toggle environment mapping ON/OFF
  G - Cycle through different environment textures

BACKGROUND:
  H - Toggle background rendering ON/OFF

FEEDBACK MODE:
  F - Toggle feedback mode ON/OFF
  , - Rotate feedback left (slower)
  . - Rotate feedback right (faster)
  - - Shrink feedback scale
  = - Grow feedback scale

FEEDBACK AS TEXTURE OPTIONS:
  T - Use feedback texture for BUMP mapping (trippy bump effects!)
  Y - Use feedback texture for ENVIRONMENT mapping (reflective feedback)
  U - Use feedback texture for BACKGROUND (recursive backgrounds)

All assignment requirements met:
✓ Renders OBJ model (bunny, dragon, or buddha)
✓ Two lights (white always on, blue toggleable)
✓ Two materials with exact specifications
✓ Three camera positions
✓ Textures (environment mapping + bump mapping)
✓ All controls documented

NEW FEATURES:
✓ Feedback texture can be used for bump/env/background mapping
✓ Camera rotation controls (latitude/longitude/distance)
✓ Toggle model rotation on/off
✓ Smooth orbital camera movement
✓ Independent control of all feedback texture applications

USAGE TIPS:
- Turn on feedback mode (F) first to generate the feedback texture
- Then use T/Y/U to apply feedback as different texture types
- Combine with camera rotation (arrows) for interesting views
- Stop model rotation (R) to focus on texture effects
- Adjust feedback parameters (,./-=-) for different effects
*/

// ===== UPDATED CONTROLS =====
/*
TEXTURE SYSTEM:
  G - Cycle ambient/environment texture (background + object env use SAME texture)
      Last option = FEEDBACK (when feedback mode is ON)
  V - Cycle bump texture
      Last option = FEEDBACK (when feedback mode is ON)

BACKGROUND MODES:
  K - Toggle between SPHERICAL and DIRECT background mapping
      SPHERICAL: Current camera-aware projection
      DIRECT: Raw texture stretched to screen
  H - Toggle background on/off

OBJECT TEXTURE MODES (priority order):
  I - Toggle UV texture mapping
  E - Toggle environment mapping
  Default: Material diffuse color

  Priority: UV Texture > Environment > Material

UV TEXTURE:
  J - Set UV texture from current ambient texture
  I - Toggle UV texture mapping on/off

FEEDBACK:
  F - Toggle feedback mode ON/OFF
      When ON, feedback becomes available as last option in G and V cycles
  - / = - Adjust feedback scale

*/
