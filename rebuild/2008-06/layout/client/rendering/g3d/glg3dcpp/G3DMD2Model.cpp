// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
#line 1 ".\\glg3dcpp\\MD2Model.cpp"
/**
 @file MD2Model.cpp

 @maintainer Morgan McGuire, matrix@graphics3d.com

 @created 2003-08-07
 @edited  2005-01-30
 */

#include "G3D/platform.h"
#if defined(G3D_WIN32) && defined(SSE)
    #include <xmmintrin.h>
#endif

#include "G3D/Log.h"
#include "G3D/BinaryInput.h"
#include "GLG3D/VARArea.h"
#include "GLG3D/MD2Model.h"
#include "GLG3D/VAR.h"
#include "G3D/fileutils.h"

namespace G3D {

MD2Model*       MD2Model::interpolatedModel      = NULL;
MD2Model::Pose  MD2Model::interpolatedPose;
VARAreaRef      MD2Model::varArea[MD2Model::NUM_VAR_AREAS];
int             MD2Model::nextVarArea            = MD2Model::NONE_ALLOCATED;
const GameTime  MD2Model::PRE_BLEND_TIME         = 1.0 / 8.0;
const double    MD2Model::hangTimePct            = 0.1;

const MD2Model::MD2AnimInfo MD2Model::animationTable[MD2Model::MAX_ANIMATIONS] = 
{
    // first, last, fps
    {   0,  39,  9, true },    // STAND
    {  40,  45, 10, true },    // RUN
    {  46,  53, 10, false },   // ATTACK
    {  54,  57,  7, false },   // PAIN_A
    {  58,  61,  7, false },   // PAIN_B
    {  62,  65,  7, false },   // PAIN_C
    {  66,  71,  7, false },   // JUMP_DOWN
    {  72,  83,  7, false },   // FLIP
    {  84,  94,  7, false },   // SALUTE
    {  95, 111, 10, false },   // FALLBACK
    { 112, 122,  7, false },   // WAVE
    { 123, 134,  6, false },   // POINT
    { 135, 153, 10, true },    // CROUCH_STAND
    { 154, 159,  7, true },    // CROUCH_WALK
    { 160, 168, 10, false },   // CROUCH_ATTACK
    { 169, 172,  7, false },   // CROUCH_PAIN
    { 173, 177,  5, false },   // CROUCH_DEATH
    { 178, 183,  7, false },   // DEATH_FALLBACK
    { 184, 189,  7, false },   // DEATH_FALLFORWARD
    { 190, 197,  7, false },   // DEATH_FALLBACKSLOW
    // JUMP is not in the table; it is handled specially
};

MD2ModelRef MD2Model::create(const std::string& filename, float s) {
    MD2Model* model = new MD2Model();
    model->load(filename, s);
    return model;
}

bool MD2Model::Pose::operator==(const MD2Model::Pose& other) const {
    return (animation == other.animation) && fuzzyEq(time, other.time);
}

const Array<MeshAlg::Face>& MD2Model::faces() const {
	return faceArray;
}

const Array<MeshAlg::Edge>& MD2Model::edges() const {
	return edgeArray;
}

const Array<MeshAlg::Vertex>& MD2Model::vertices() const {
	return vertexArray;
}

const Array<MeshAlg::Face>& MD2Model::weldedFaces() const {
	return weldedFaceArray;
}

const Array<MeshAlg::Edge>& MD2Model::weldedEdges() const {
	return weldedEdgeArray;
}

const Array<MeshAlg::Vertex>& MD2Model::weldedVertices() const {
	return weldedVertexArray;
}

void MD2Model::computeFrameNumbers(const MD2Model::Pose& pose, int& kf0, int& kf1, double& alpha) {

    if (pose.time < 0) {
        Animation a = pose.animation;
        
        if (pose.animation == JUMP) {
            a = JUMP_UP;
        } else {
        }

        debugAssert(iAbs(a) < MAX_ANIMATIONS);

        if (a >= 0) {
            kf1 = animationTable[a].first;
        } else {
            kf1 = animationTable[-a].last;
        }

        alpha = clamp(1 + (pose.time / PRE_BLEND_TIME), 0, 1);

        if ((pose.preFrameNumber >= 0) && (pose.preFrameNumber < 197)) {
            kf0 = pose.preFrameNumber;
        } else {
            // Illegal pose number; just hold the first frame
            kf0 = kf1;
        }

        return;
    }

    // Assume time is positive
    if (pose.animation == JUMP) {
        // Jump is special because it is two animations pasted together

        // Time to jump up (== time to jump down)
        GameTime upTime = animationLength(JUMP_UP);

        // Make the time on the right interval
        GameTime time = iWrap(iRound(pose.time * 1000), iRound(1000 * upTime * (2 + hangTimePct))) / 1000.0;

        if (time < upTime) {
            // Jump up
            computeFrameNumbers(Pose(JUMP_UP, time), kf0, kf1, alpha);
        } else if (time < upTime * (1 + hangTimePct)) {
            // Hold at the peak
            computeFrameNumbers(Pose(JUMP_UP, upTime), kf0, kf1, alpha);
        } else {
            // Jump down
            computeFrameNumbers(Pose(JUMP_DOWN, time - upTime * (1 + hangTimePct)), kf0, kf1, alpha);
        }

        return;
    }

    Animation a = (Animation)iAbs(pose.animation);
    debugAssert(a < MAX_ANIMATIONS);

    // Figure out how far between frames we are
    const MD2AnimInfo& anim = animationTable[a];
    GameTime time = pose.time;
    GameTime len = animationLength(a);

    if (pose.animation < 0) {
        // Run the animation backwards
        time = len - time;
    }

    int totalFrames = anim.last - anim.first + 1;

    // Number of frames into the animation
    double frames = time * anim.fps;

    int iframes   = iFloor(frames);

    if (anim.loops) {
        kf0   = anim.first + iWrap(iframes, totalFrames);
        kf1   = anim.first + iWrap((iframes + 1), totalFrames);
        alpha = frames - iframes;
    } else {
        kf0   = anim.first + iMin(iframes, totalFrames - 1);
        kf1   = anim.first + iMin((iframes + 1), totalFrames - 1);
        alpha = frames - iframes;
    }
}

void MD2Model::Pose::doSimulation(
    GameTime dt,
    bool crouching,
    bool movingForward,
    bool movingBackward,
    bool attack,
    bool jump,
    bool flip,
    bool salute,
    bool fallback,
    bool wave,
    bool point,
    bool death1,
    bool death2,
    bool death3,
    bool pain1,
    bool pain2,
    bool pain3) {

    Pose currentPose = *this;

    time += dt;

    if (animationDeath(animation)) {
        // Can't recover from a death pose
        return;
    }

    if (death1 || death2 || death3) {
        // Death interrupts anything
        preFrameNumber = getFrameNumber(currentPose);
        time           = -PRE_BLEND_TIME;
        if (crouching) {
            animation  = CROUCH_DEATH;
        } else if (death1) {
            animation  = DEATH_FALLBACK;
        } else if (death2) {
            animation  = DEATH_FALLFORWARD;
        } else if (death3) {
            animation  = DEATH_FALLBACKSLOW;
        }
        return;
    }

    if ((pain1 || pain2 || pain3) && ! animationPain(animation)) {
        // Pain interrupts anything but death
        preFrameNumber = getFrameNumber(currentPose);
        time           = -PRE_BLEND_TIME;
        if (crouching) {
            animation  = CROUCH_PAIN;
        } else if (pain1) {
            animation  = PAIN_A;
        } else if (pain2) {
            animation  = PAIN_B;
        } else if (pain3) {
            animation  = PAIN_C;
        }
        return;
    }

    // End of an animation
    if (! animationLoops(animation) &&
        (time >= animationLength(animation))) {
        animation = STAND;
    }

    // Run
    if (movingForward) {
        if ((! animationRunForward(animation)) && animationInterruptible(animation)) {
            // Start running
            animation = RUN;
        }
    } else if (movingBackward) {
        if ((! animationRunBackward(animation)) && animationInterruptible(animation)) {
            // Start running
            animation = RUN_BACKWARD;
        }
    } else {
        if (animationRun(animation)) {
            // Stop running
            animation = STAND;
        }
    }

    if (animationInterruptible(animation)) {

        if (attack) {
            animation = ATTACK;
        } else if (jump && ! animationJump(animation)) {
            animation = JUMP;
        } else if (flip) {
            animation = FLIP;
        } else if (salute) {
            animation = SALUTE;
        } else if (fallback) {
            animation = FALLBACK;
        } else if (wave) {
            animation = WAVE;
        } else if (point) {
            animation = POINT;
        }
    }

    // Crouch
    if (crouching) {
        // Move to a crouch if necessary
        switch (animation) {
        case STAND:
            animation = CROUCH_STAND;
            break;

        case RUN:
            animation = CROUCH_WALK;
            break;

        case RUN_BACKWARD:
            animation = CROUCH_WALK_BACKWARD;
            break;

        case ATTACK:
            animation = CROUCH_ATTACK;
            break;

        default:;
        // We don't allow crouch during pain or other actions
        }
    } else {

        // Move to a crouch if necessary
        switch (animation) {
        case CROUCH_STAND:
            animation = STAND;
            break;

        case CROUCH_WALK:
            animation = RUN;
            break;

        case CROUCH_WALK_BACKWARD:
            animation = RUN_BACKWARD;
            break;

        case CROUCH_ATTACK:
            animation = ATTACK;
            break;

        default:;
        // We don't allow standing up during pain or other actions
        }
    }

    // Blend in old animation
    if (animation != currentPose.animation) {
        preFrameNumber = getFrameNumber(currentPose);
        time           = -PRE_BLEND_TIME;
    }
}

bool MD2Model::animationRun(Animation a) {
    return (iAbs(a) == RUN) || (iAbs(a) == CROUCH_WALK);
}

bool MD2Model::animationRunForward(Animation a) {
    return (a == RUN) || (a == CROUCH_WALK);
}

bool MD2Model::animationRunBackward(Animation a) {
    return (a == RUN_BACKWARD) || (a == CROUCH_WALK_BACKWARD);
}

bool MD2Model::animationStand(Animation a) {
    return (a == STAND) || (a == CROUCH_STAND);
}

bool MD2Model::animationAttack(Animation a) {
    return (a == ATTACK) || (a == CROUCH_ATTACK);
}

bool MD2Model::animationJump(Animation a) {
    return (a == JUMP) || (a == JUMP_UP) || (a == JUMP_DOWN);
}

bool MD2Model::animationInterruptible(Animation a) {
    return (! animationAttack(a)) && (! animationDeath(a)) && (! animationPain(a));
}

bool MD2Model::animationPain(Animation a) {
    return (a == CROUCH_PAIN) || ((a >= PAIN_A) && (a <= PAIN_C));
}

bool MD2Model::animationCrouch(Animation a) {
    return (a >= CROUCH_STAND) && (a <= CROUCH_DEATH);
}

bool MD2Model::animationDeath(Animation a) {
    return (a >= CROUCH_DEATH) && (a <= DEATH_FALLBACKSLOW);
}

bool MD2Model::animationLoops(Animation a) {
    if (a == JUMP) {
        return false;
    }

    a = (Animation)iAbs(a);
    debugAssert(a < MAX_ANIMATIONS);
    return animationTable[a].loops;
}

GameTime MD2Model::animationLength(Animation a) {
    if (a == JUMP) {
        return animationLength(JUMP_DOWN) * (2 + hangTimePct);
    }

    a = (Animation)iAbs(a);
    debugAssert(a < MAX_ANIMATIONS);

    const MD2AnimInfo& info = animationTable[a];

    if (info.loops) {
        return (info.last - info.first + 1) / (double) info.fps;
    } else {
        return (info.last - info.first) / (double) info.fps;
    }
}

int MD2Model::getFrameNumber(const Pose& pose) {
    // Return the frame we're about to go to.
    int kf0, kf1;
    double alpha;
    computeFrameNumbers(pose, kf0, kf1, alpha);
    return kf1;
}

static const uint32 maxVARVerts = 1600; 

void MD2Model::allocateVertexArrays(RenderDevice* renderDevice) {
    (void)renderDevice;
    size_t size = maxVARVerts * (24 + sizeof(Vector3) * 2 + sizeof(Vector2int16));

    for (int i = 0; i < NUM_VAR_AREAS; ++i) {
        varArea[i] = VARArea::create(size);
    }

    if (varArea[NUM_VAR_AREAS - 1].isNull()) {
        nextVarArea = NONE_ALLOCATED;
        Log::common()->println("\n*******\nCould not allocate vertex arrays.");
        return;
    }

    nextVarArea = 0;
}

PosedModelRef MD2Model::pose(const CoordinateFrame& cframe, const Pose& pose) {
    return new PosedMD2Model(this, cframe, pose, false, GMaterial());
}

PosedModelRef MD2Model::pose(const CoordinateFrame& cframe, const Pose& pose, const GMaterial& mat) {
    return new PosedMD2Model(this, cframe, pose, true, mat);
}

void MD2Model::render(RenderDevice* renderDevice, const Pose& pose) {

    bool tooBig = ((int)maxVARVerts < keyFrame[0].vertexArray.size());
    bool useVAR = (nextVarArea != NONE_ALLOCATED) && ! tooBig;
   
    if (! useVAR && ! tooBig) {
        // Try to allocate some memory
        allocateVertexArrays(renderDevice);
        useVAR = (nextVarArea != NONE_ALLOCATED);
    }

    getGeometry(pose, interpolatedFrame);

    renderDevice->pushState();
        renderDevice->setShadeMode(RenderDevice::SHADE_SMOOTH);

        // Quake's triangles are backwards of OpenGL in our coordinate
        // system, so cull front faces instead of back faces.

        const Array<Vector3>& vertexArray   = interpolatedFrame.vertexArray;
        const Array<Vector3>& normalArray   = interpolatedFrame.normalArray;

        if (useVAR) {

            // Upload the arrays (System::memcpy is no faster than memcpy for VAR memory)
            debugAssert(! varArea[nextVarArea].isNull());
            varArea[nextVarArea]->reset();

            debugAssert(! varArea[nextVarArea].isNull());
            VAR varTexCoord(_texCoordArray, varArea[nextVarArea]);
            VAR varNormal  (normalArray,   varArea[nextVarArea]);
            VAR varVertex  (vertexArray,   varArea[nextVarArea]);

            renderDevice->setTextureMatrix(0, texFrame);

            renderDevice->beginIndexedPrimitives();
                renderDevice->setTexCoordArray(0, varTexCoord);
                renderDevice->setNormalArray(varNormal);
                renderDevice->setVertexArray(varVertex);
                renderDevice->sendIndices(RenderDevice::TRIANGLES, indexArray);
            renderDevice->endIndexedPrimitives();
            
            nextVarArea = (nextVarArea + 1) % NUM_VAR_AREAS;

        } else {

            // No VAR available; use the default rendering path
            glFrontFace(GL_CW);

            for (int p = 0; p < primitiveArray.size(); ++p) {
    
                const Primitive&          primitive = primitiveArray[p];
                const int                 n         = primitive.pvertexArray.size();
                const Primitive::PVertex* pvertex   = primitive.pvertexArray.getCArray();

                renderDevice->beginPrimitive(primitive.type);

                    const Vector3* normal = normalArray.getCArray();
                    const Vector3* vertex = vertexArray.getCArray();

                    for (int i = 0; i < n; ++i) {
                        const int v = pvertex[i].index;
                        renderDevice->setTexCoord(0, pvertex[i].texCoord);
                        renderDevice->setNormal(normal[v]);
                        renderDevice->sendVertex(vertex[v]);
                    }
                renderDevice->endPrimitive();
            }
            glFrontFace(GL_CCW);
        }

    renderDevice->popState();
    
}

void MD2Model::debugRenderWireframe(RenderDevice* renderDevice, const Pose& pose) {
    getGeometry(pose, interpolatedFrame);

    renderDevice->pushState();
        renderDevice->setDepthTest(RenderDevice::DEPTH_LEQUAL);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        renderDevice->setPolygonOffset(-.1);
        renderDevice->setColor(Color3::black());
        
        renderDevice->beginPrimitive(RenderDevice::TRIANGLES);
        for (int i = 0; i < indexArray.size(); ++i) {
            renderDevice->sendVertex(interpolatedFrame.vertexArray[indexArray[i]]);
        }
        renderDevice->endPrimitive();

        renderDevice->setPolygonOffset(0.0);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    renderDevice->popState();
}

 
size_t MD2Model::mainMemorySize() const {

    size_t frameSize   = keyFrame.size() * (sizeof(PackedGeometry)  + (sizeof(Vector3) + sizeof(uint8)) * keyFrame[0].vertexArray.size());
    size_t indexSize   = indexArray.size() * sizeof(int);
    size_t faceSize    = faceArray.size() * sizeof(MeshAlg::Face);
    size_t texSize     = _texCoordArray.size() * sizeof(Vector2int16);
    size_t valentSize  = vertexArray.size() * sizeof(Array<MeshAlg::Vertex>);
    for (int i = 0; i < vertexArray.size(); ++i) {
        valentSize += vertexArray[i].faceIndex.size() * sizeof(int);
        valentSize += vertexArray[i].edgeIndex.size() * sizeof(int);
    }

    size_t primitiveSize  = primitiveArray.size() * sizeof(Primitive);
    for (int i = 0; i < primitiveArray.size(); ++i) {
        primitiveSize += primitiveArray[i].pvertexArray.size() * sizeof(Primitive::PVertex);
    }

    size_t edgeSize    = edgeArray.size() * sizeof(MeshAlg::Edge);

    return sizeof(MD2Model) + frameSize + indexSize + faceSize + valentSize + primitiveSize + texSize + edgeSize;
}

MeshAlg::Geometry MD2Model::interpolatedFrame;

#ifdef G3D_WIN32
    // Supress warnings about mutating ebx and ebp; we 
    // push and pop them during the asm code of getGeometry
    // to get 2 extra registers
    #pragma warning( push )
    #pragma warning( disable : 4731 )
#endif

void MD2Model::getGeometry(const Pose& pose, MeshAlg::Geometry& out) const {
    
    const int numVertices = keyFrame[0].vertexArray.size();

    out.vertexArray.resize(numVertices, DONT_SHRINK_UNDERLYING_ARRAY);
    out.normalArray.resize(numVertices, DONT_SHRINK_UNDERLYING_ARRAY);

    if ((interpolatedModel == this) && (pose == interpolatedPose)) {
        // We're being asked to recompute a pose we have cached.
        if (&out != &interpolatedFrame) {
            // Copy from the cache
            System::memcpy(out.vertexArray.getCArray(), interpolatedFrame.vertexArray.getCArray(), sizeof(Vector3) * interpolatedFrame.vertexArray.size());
            System::memcpy(out.normalArray.getCArray(), interpolatedFrame.normalArray.getCArray(), sizeof(Vector3) * interpolatedFrame.vertexArray.size());
        }

        return;
    }

    if (&out == &interpolatedFrame) {
        // Make a note about what the cache contains
        interpolatedPose  = pose;
        interpolatedModel = const_cast<MD2Model*>(this);
    }

    double alpha;
    int i0, i1;

    computeFrameNumbers(pose, i0, i1, alpha);

    if ((i0 >= keyFrame.size()) || (i1 >= keyFrame.size())) {
        // This animation is not supported by this model.
        i0 = 0;
        i1 = 0;
        alpha = 0;
    }

    const PackedGeometry& frame0 = keyFrame[i0];
    const PackedGeometry& frame1 = keyFrame[i1];

    // To use SSE both the compiler and the processor must support it
    #if defined(SSE) && defined(G3D_WIN32)
        bool useSSE = System::hasSSE();
    #else
        bool useSSE = false;
    #endif

    if (! useSSE) {
        const Vector3*  v0 = frame0.vertexArray.getCArray();
        const Vector3*  v1 = frame1.vertexArray.getCArray();
    
        const uint8*    n0 = frame0.normalArray.getCArray();
        const uint8*    n1 = frame1.normalArray.getCArray();

        Vector3*        vI = out.vertexArray.getCArray();
        Vector3*        nI = out.normalArray.getCArray();

        for (int v = numVertices - 1; v >= 0; --v) {
            vI[v] = v0[v].lerp(v1[v], alpha);
            nI[v] = normalTable[n0[v]].lerp(normalTable[n1[v]], alpha);
        }

        return;
    }

    // Put this code inside an ifdef because it won't compile
    // on non-SSE compilers otherwise.
    #if defined(SSE) && defined(G3D_WIN32)
        // The high performance path interpolates between two arrays of floats.
        // We first convert the vertices and normals into this format.

        // n0 and v0 are first moved to the interpolated frame then
        // lerped in place

        const int numFloats = numVertices * 3;
    
        static Array<Vector3> normal1;

        normal1.resize(numVertices, DONT_SHRINK_UNDERLYING_ARRAY);

        {
            // Expand the normals out
            const uint8* n0Index = frame0.normalArray.getCArray();
            const uint8* n1Index = frame1.normalArray.getCArray();

            Vector3* n0Vector = out.normalArray.getCArray();
            Vector3* n1Vector = normal1.getCArray();

            for (int i = numVertices - 1; i >= 0; --i) {
                n0Vector[i] = normalTable[n0Index[i]];
                n1Vector[i] = normalTable[n1Index[i]];
            }
        }

        const float* v0 = reinterpret_cast<const float*>(frame0.vertexArray.getCArray());
        const float* v1 = reinterpret_cast<const float*>(frame1.vertexArray.getCArray());

        const float* n1 = reinterpret_cast<const float*>(normal1.getCArray());

        // Interpolated values
        float* vI = reinterpret_cast<float*>(out.vertexArray.getCArray());
        float* nI = reinterpret_cast<float*>(out.normalArray.getCArray());

        // Copy over vertices so we can mutate them in place
        System::memcpy(vI, v0, numFloats * sizeof(float));

        alwaysAssertM(((int)v1 % 16) == 0, "SEE array not aligned to 16-bytes");
        alwaysAssertM(((int)vI % 16) == 0, "SEE array not aligned to 16-bytes");
        alwaysAssertM(((int)n1 % 16) == 0, "SEE array not aligned to 16-bytes");
        alwaysAssertM(((int)nI % 16) == 0, "SEE array not aligned to 16-bytes");

        const int num128 = numFloats / sizeof(float);

        debugAssert(frame1.vertexArray.size() * 3 == numFloats);
        debugAssert(normal1.size() * 3 == numFloats);

        // Spread alpha across a vector
        const __m128 alpha128 = _mm_set_ps(alpha, alpha, alpha, alpha);

        // Our goal:
        //   vI = vI + (v1 - vI) * alpha
        //   nI = nI + (n1 - nI) * alpha
        __asm {
            mov     ecx,  num128
            movaps  xmm7, alpha128

            // Set up source and destination registers
            mov     edi, vI
            mov     esi, v1

            mov     edx, nI
            mov     eax, n1

        beginLoop:
            // Load vI and nI
            movaps  xmm0, [edi]
            movaps  xmm2, [edx]

            // Load v1 and n1
            movaps  xmm1, [esi]
            movaps  xmm3, [eax]

            // Compute (v1 - v0) and (n1 - n0)
            subps   xmm1, xmm0
            subps   xmm3, xmm2

            // Multiply each by alpha
            mulps   xmm1, xmm7
            mulps   xmm3, xmm7

            // Add the totals to v0 and n0
            addps   xmm0, xmm1
            addps   xmm2, xmm3

            // Store the results back in vI and nI
            movaps  [edi], xmm0
            movaps  [edx], xmm2

            // Increment all pointers
            add     edi, 16
            add     esi, 16
            add     edx, 16
            add     eax, 16

            dec     ecx
            jnz     beginLoop
        }
       
        // The last few floats may have been missed by the previous loop.
        for (int i = num128 * 4; i < numFloats; ++i) {
            vI[i] = vI[i] + (v1[i] - vI[i]) * alpha;
            nI[i] = nI[i] + (n1[i] - nI[i]) * alpha;
        }

    #endif
}

#ifdef G3D_WIN32
    #pragma warning( pop )
#endif

//////////////////////////////////////////////////////////////////////////

MD2Model::PosedMD2Model::PosedMD2Model(
    MD2ModelRef                 _model,
    const CoordinateFrame&      _cframe,
    const Pose&                 _pose,
    bool                        _useMat,
    const GMaterial&            _mat) :
     model(_model), 
     cframe(_cframe),
     pose(_pose),
     useMaterial(_useMat),
     material(_mat) {
}

std::string MD2Model::PosedMD2Model::name() const {
    return model->name();
}

void MD2Model::PosedMD2Model::getCoordinateFrame(CoordinateFrame& c) const {
    c = cframe;
}

const MeshAlg::Geometry& MD2Model::PosedMD2Model::objectSpaceGeometry() const {
    if (geometry.vertexArray.size() == 0) {
        model->getGeometry(pose, const_cast<PosedMD2Model*>(this)->geometry);
    }

    return geometry;
}

const Array<int>& MD2Model::PosedMD2Model::triangleIndices() const {
    return model->indexArray;
}

const Array<MeshAlg::Face>& MD2Model::PosedMD2Model::faces() const {
    return model->faceArray;
}

const Array<MeshAlg::Edge>& MD2Model::PosedMD2Model::edges() const {
    return model->edgeArray;
}

const Array<MeshAlg::Vertex>& MD2Model::PosedMD2Model::vertices() const {
    return model->vertexArray;
}

const Array<MeshAlg::Face>& MD2Model::PosedMD2Model::weldedFaces() const {
    return model->weldedFaceArray;
}

const Array<MeshAlg::Edge>& MD2Model::PosedMD2Model::weldedEdges() const {
    return model->weldedEdgeArray;
}

const Array<MeshAlg::Vertex>& MD2Model::PosedMD2Model::weldedVertices() const {
    return model->weldedVertexArray;
}

void MD2Model::PosedMD2Model::getObjectSpaceBoundingSphere(Sphere& s) const {
    s = model->animationBoundingSphere[iAbs(pose.animation)];
}

void MD2Model::PosedMD2Model::getObjectSpaceBoundingBox(Box& b) const {
    b = model->animationBoundingBox[iAbs(pose.animation)];
}

int MD2Model::PosedMD2Model::numBoundaryEdges() const {
    return model->numBoundaryEdges;
}

int MD2Model::PosedMD2Model::numWeldedBoundaryEdges() const {
    return model->numWeldedBoundaryEdges;
}

void MD2Model::PosedMD2Model::render(RenderDevice* renderDevice) const {
    renderDevice->pushState();
        renderDevice->setObjectToWorldMatrix(coordinateFrame());
        if (useMaterial && renderDevice->colorWrite()) {
            material.configure(renderDevice);
        }
        model->render(renderDevice, pose);
    renderDevice->popState();
}

const Array<Vector3>& MD2Model::PosedMD2Model::objectSpaceFaceNormals(bool normalize) const {
    if (faceNormals.size() == 0) {
        MeshAlg::computeFaceNormals(objectSpaceGeometry().vertexArray, faces(), 
            const_cast<PosedMD2Model*>(this)->faceNormals, true);
    }

    return faceNormals;
}

}

// ---- merged from G3DMD2Model_load.cpp ----
namespace G3D {
Vector3 MD2Model::normalTable[162];

class MD2ModelHeader {
public:
    int magic; 
    int version; 
    int skinWidth; 
    int skinHeight; 
    int frameSize; 
    int numSkins; 
    int numVertices; 
    int numTexCoords; 
    int numTriangles; 
    int numGlCommands; 
    int numFrames; 
    int offsetSkins; 
    int offsetTexCoords; 
    int offsetTriangles; 
    int offsetFrames; 
    int offsetGlCommands; 
    int offsetEnd;

    void deserialize(BinaryInput& b) {
        magic               = b.readInt32();
        version             = b.readInt32(); 
        skinWidth           = b.readInt32(); 
        skinHeight          = b.readInt32(); 
        frameSize           = b.readInt32(); 
        numSkins            = b.readInt32(); 
        numVertices         = b.readInt32(); 
        numTexCoords        = b.readInt32(); 
        numTriangles        = b.readInt32(); 
        numGlCommands       = b.readInt32(); 
        numFrames           = b.readInt32(); 
        offsetSkins         = b.readInt32(); 
        offsetTexCoords     = b.readInt32(); 
        offsetTriangles     = b.readInt32(); 
        offsetFrames        = b.readInt32(); 
        offsetGlCommands    = b.readInt32(); 
        offsetEnd           = b.readInt32();

    }
};

struct MD2Frame {
public:
   Vector3          scale;
   Vector3          translate;
   std::string      name;

   void deserialize(BinaryInput& b) {
       scale.deserialize(b);
       translate.deserialize(b);
       name = b.readString(16);
   }
};

void MD2Model::reset() {
    _textureFilenames.clear();
    keyFrame.clear();
    primitiveArray.clear();
    indexArray.clear();
    _texCoordArray.clear();
    faceArray.clear();
    vertexArray.clear();
    edgeArray.clear();
}

void MD2Model::load(const std::string& filename, float resize) {

    // If models are being reloaded it is dangerous to trust the interpolation cache.
    interpolatedModel = NULL;

    alwaysAssertM(fileExists(filename), std::string("Can't find \"") + filename + "\"");

    setNormalTable();

    // Clear out
    reset();

    BinaryInput b(filename, G3D_LITTLE_ENDIAN);

    MD2ModelHeader header;

    header.deserialize(b);
    debugAssert(header.version == 8);
    debugAssert(header.numVertices <= 4096);

    keyFrame.resize(header.numFrames);
    Array<Vector3> frameMin(header.numFrames); 
    Array<Vector3> frameMax(header.numFrames);
    Array<double>  frameRad(header.numFrames);

    Vector3 min  = Vector3::inf();
    Vector3 max  = -Vector3::inf();
    double  rad  = 0;

    if (header.numVertices < 3) {
        Log::common()->printf("\n*****************\nWarning: \"%s\" is corrupted and is not being loaded.\n", filename.c_str());
        return;
    }

    loadTextureFilenames(b, header.numSkins, header.offsetSkins);

    for (int f = 0; f < keyFrame.size(); ++f) {
        MD2Frame md2Frame;

        b.setPosition(header.offsetFrames + f * header.frameSize);
        md2Frame.deserialize(b);

        // Read the vertices for the frame
        keyFrame[f].vertexArray.resize(header.numVertices);
        keyFrame[f].normalArray.resize(header.numVertices);

        // Per-pose bounds
        Vector3 min_1  = Vector3::inf();
        Vector3 max_1  = -Vector3::inf();
        double  rad_1  = 0;

        // Quake's axes are permuted and scaled
        double scale[3]   = {-.07, .07, -.07};
        int    permute[3] = {2, 0, 1};
        int v, i;
        for (v = 0; v < header.numVertices; ++v) {

            Vector3& vertex = keyFrame[f].vertexArray[v];
            for (i = 0; i < 3; ++i) {
                vertex[permute[i]] = (b.readUInt8() * md2Frame.scale[i] + md2Frame.translate[i]) * scale[permute[i]];
            }

            vertex *= resize;

            uint8 normalIndex = b.readUInt8();
            debugAssert(normalIndex < 162);
            keyFrame[f].normalArray[v] = normalIndex;

            min_1 = min_1.min(vertex);
            max_1 = max_1.max(vertex);

            if (vertex.squaredMagnitude() > rad_1) {
                rad_1 = vertex.squaredMagnitude();
            }
        }

        frameMin[f] = min_1;
        frameMax[f] = max_1;
        frameRad[f] = sqrt(rad_1);

        min = min.min(min_1);
        max = max.max(max_1);

        if (rad_1 > rad) {
            rad = rad_1;
        }
    }

    // Compute per-animation bounds based on frame bounds
    for (int a = 0; a < JUMP; ++a) {
        const int first = animationTable[a].first;
        const int last  = animationTable[a].last;

        if ((first < header.numFrames) && (last < header.numFrames)) {
            Vector3 min = frameMin[first];
            Vector3 max = frameMax[first];
            double rad  = frameRad[first];

            for (int i = first + 1; i <= last; ++i) {
                min = min.min(frameMin[i]);
                max = max.max(frameMax[i]);
                rad = G3D::max(rad, frameRad[i]);
            }

            animationBoundingBox[a]    = Box(min, max);

			// Sometimes the sphere bounding the box is tighter than the one we calculated.
			const double boxRadSq = (max-min).squaredMagnitude()*0.25;

			if(boxRadSq >= rad*rad){
				animationBoundingSphere[a] = Sphere(Vector3::zero(), rad);
			}else{
				animationBoundingSphere[a] = Sphere((max+min)*0.5, sqrt(boxRadSq));
			}

        } else {
            // This animation is not supported by this model
            animationBoundingBox[a]    = Box(Vector3::zero(), Vector3::zero());
            animationBoundingSphere[a] = Sphere(Vector3::zero(), 0);
        }
    }

    animationBoundingBox[JUMP] = animationBoundingBox[JUMP_DOWN];
    animationBoundingSphere[JUMP] = animationBoundingSphere[JUMP_DOWN];

    boundingBox    = Box(min, max);
    boundingSphere = Sphere(Vector3::zero(), sqrt(rad));

    // Load the texture coords
    texFrame.rotation[0][0] = 1.0 / header.skinWidth; 
    texFrame.rotation[1][1] = 1.0 / header.skinHeight;

    Array<Vector2int16> fileTexCoords(header.numTexCoords);
    b.setPosition(header.offsetTexCoords);
    for (int t = 0; t < fileTexCoords.size(); ++t) {
        fileTexCoords[t].x = b.readUInt16();
        fileTexCoords[t].y = b.readUInt16();
    }

    // The indices for the texture coords (which don't match the
    // vertex indices originally).
    indexArray.resize(header.numTriangles * 3);
    Array<Vector2int16> index_texCoordArray(indexArray.size());

    // Read the triangles, reversing them to get triangle list order
    b.setPosition(header.offsetTriangles);
    for (int t = header.numTriangles - 1; t >= 0; --t) {

        for (int i = 2; i >= 0; --i) {
            indexArray[t * 3 + i] = b.readUInt16();
        }

        for (int i = 2; i >= 0; --i) {
            index_texCoordArray[t * 3 + i] = fileTexCoords[b.readUInt16()];
        }
    }

    computeTexCoords(index_texCoordArray);

    // Read the primitives
    {
        primitiveArray.clear();
        b.setPosition(header.offsetGlCommands);
        
        int n = b.readInt32();

        while (n != 0) {
            Primitive& primitive = primitiveArray.next();

            if (n > 0) {
                primitive.type = RenderDevice::TRIANGLE_STRIP;
            } else {
                primitive.type = RenderDevice::TRIANGLE_FAN;
                n = -n;
            }

            primitive.pvertexArray.resize(n);

            Array<Primitive::PVertex>&  pvertex = primitive.pvertexArray;

            for (int i = 0; i < pvertex.size(); ++i) {
                pvertex[i].texCoord.x = b.readFloat32();
                pvertex[i].texCoord.y = b.readFloat32();
                pvertex[i].index      = b.readInt32();
            }

            n = b.readInt32();
        }
    }

    MeshAlg::computeAdjacency(keyFrame[0].vertexArray, indexArray, faceArray, edgeArray, vertexArray);
    weldedFaceArray = faceArray;
    weldedEdgeArray = edgeArray;
    weldedVertexArray = vertexArray;
    MeshAlg::weldAdjacency(keyFrame[0].vertexArray, weldedFaceArray, weldedEdgeArray, weldedVertexArray);

    numBoundaryEdges = MeshAlg::countBoundaryEdges(edgeArray);
    numWeldedBoundaryEdges = MeshAlg::countBoundaryEdges(weldedEdgeArray);
}

void MD2Model::loadTextureFilenames(BinaryInput& b, int num, int offset) {

    _textureFilenames.resize(num);
    b.setPosition(offset);
    for (int t = 0; t < num; ++t) {
        _textureFilenames[t] = b.readString();
    }
}

void MD2Model::computeTexCoords(
    const Array<Vector2int16>&   inCoords) {

    int numVertices = keyFrame[0].vertexArray.size();

    // Table mapping original vertex indices to alternative locations
    // for that vertex (corresponding to different texture coords).
    // A zero length array means a vertex that was not yet seen.
    Array< Array<int> > cloneListArray(numVertices);

    _texCoordArray.resize(numVertices);

    // Walk through the index array and inCoords array
    for (int i = 0; i < indexArray.size(); ++i) {
        // Texture coords
        const Vector2int16& coords = inCoords[i];

        // Vertex index
        const int v = indexArray[i];

        // cloneList[vertex index] = vertex index of clone
        Array<int>& cloneList = cloneListArray[v];

        if (cloneList.size() == 0) {
            // We've never seen this vertex before, so assign it
            // the texture coordinates we already have.
            cloneList.append(v);
            _texCoordArray[v] = coords;

        } else {
            bool foundMatch = false;

            // Walk through the clones and see if one has the same tex coords
            for (int c = 0; c < cloneList.size(); ++c) {
                const int clone = cloneList[c];

                if (_texCoordArray[clone] == coords) {
                    // Found a match
                    foundMatch = true;

                    // Replace the index with the clone's index
                    indexArray[i] = clone;

                    // The texture coordinates are already assigned
                    break;
                }
            }

            if (! foundMatch) {
                // We have a new vertex.  Add it to the list of vertices
                // cloned from the original.
                const int clone = numVertices;
                cloneList.append(clone);

                // Overwrite the index array entry
                indexArray[i] = clone;

                // Add the texture coordinates
                _texCoordArray.append(coords);

                // Clone the vertex in every key pose.
                for (int k = 0; k < keyFrame.size(); ++k) {
                    keyFrame[k].vertexArray.append(keyFrame[k].vertexArray[v]);
                    keyFrame[k].normalArray.append(keyFrame[k].normalArray[v]);
                }

                ++numVertices;
            }
        }
    }
}

void MD2Model::setNormalTable() {
    if (normalTable[0].y != 0) {
        // The table has already been initialized
        return;
    }

    // Initialize the global table
    normalTable[  0] = Vector3(0.000000f, 0.850651f, 0.525731f);
    normalTable[  1] = Vector3(-0.238856f, 0.864188f, 0.442863f);
    normalTable[  2] = Vector3(0.000000f, 0.955423f, 0.295242f);
    normalTable[  3] = Vector3(-0.500000f, 0.809017f, 0.309017f);
    normalTable[  4] = Vector3(-0.262866f, 0.951056f, 0.162460f);
    normalTable[  5] = Vector3(0.000000f, 1.000000f, 0.000000f);
    normalTable[  6] = Vector3(-0.850651f, 0.525731f, 0.000000f);
    normalTable[  7] = Vector3(-0.716567f, 0.681718f, 0.147621f);
    normalTable[  8] = Vector3(-0.716567f, 0.681718f, -0.147621f);
    normalTable[  9] = Vector3(-0.525731f, 0.850651f, 0.000000f);
    normalTable[ 10] = Vector3(-0.500000f, 0.809017f, -0.309017f);
    normalTable[ 11] = Vector3(0.000000f, 0.850651f, -0.525731f);
    normalTable[ 12] = Vector3(0.000000f, 0.955423f, -0.295242f);
    normalTable[ 13] = Vector3(-0.238856f, 0.864188f, -0.442863f);
    normalTable[ 14] = Vector3(-0.262866f, 0.951056f, -0.162460f);
    normalTable[ 15] = Vector3(-0.147621f, 0.716567f, 0.681718f);
    normalTable[ 16] = Vector3(-0.309017f, 0.500000f, 0.809017f);
    normalTable[ 17] = Vector3(-0.425325f, 0.688191f, 0.587785f);
    normalTable[ 18] = Vector3(-0.525731f, 0.000000f, 0.850651f);
    normalTable[ 19] = Vector3(-0.442863f, 0.238856f, 0.864188f);
    normalTable[ 20] = Vector3(-0.681718f, 0.147621f, 0.716567f);
    normalTable[ 21] = Vector3(-0.587785f, 0.425325f, 0.688191f);
    normalTable[ 22] = Vector3(-0.809017f, 0.309017f, 0.500000f);
    normalTable[ 23] = Vector3(-0.864188f, 0.442863f, 0.238856f);
    normalTable[ 24] = Vector3(-0.688191f, 0.587785f, 0.425325f);
    normalTable[ 25] = Vector3(-0.681718f, -0.147621f, 0.716567f);
    normalTable[ 26] = Vector3(-0.809017f, -0.309017f, 0.500000f);
    normalTable[ 27] = Vector3(-0.850651f, 0.000000f, 0.525731f);
    normalTable[ 28] = Vector3(-0.850651f, -0.525731f, 0.000000f);
    normalTable[ 29] = Vector3(-0.864188f, -0.442863f, 0.238856f);
    normalTable[ 30] = Vector3(-0.955423f, -0.295242f, 0.000000f);
    normalTable[ 31] = Vector3(-0.951056f, -0.162460f, 0.262866f);
    normalTable[ 32] = Vector3(-1.000000f, 0.000000f, 0.000000f);
    normalTable[ 33] = Vector3(-0.955423f, 0.295242f, 0.000000f);
    normalTable[ 34] = Vector3(-0.951056f, 0.162460f, 0.262866f);
    normalTable[ 35] = Vector3(-0.864188f, 0.442863f, -0.238856f);
    normalTable[ 36] = Vector3(-0.951056f, 0.162460f, -0.262866f);
    normalTable[ 37] = Vector3(-0.809017f, 0.309017f, -0.500000f);
    normalTable[ 38] = Vector3(-0.864188f, -0.442863f, -0.238856f);
    normalTable[ 39] = Vector3(-0.951056f, -0.162460f, -0.262866f);
    normalTable[ 40] = Vector3(-0.809017f, -0.309017f, -0.500000f);
    normalTable[ 41] = Vector3(-0.525731f, 0.000000f, -0.850651f);
    normalTable[ 42] = Vector3(-0.681718f, 0.147621f, -0.716567f);
    normalTable[ 43] = Vector3(-0.681718f, -0.147621f, -0.716567f);
    normalTable[ 44] = Vector3(-0.850651f, 0.000000f, -0.525731f);
    normalTable[ 45] = Vector3(-0.688191f, 0.587785f, -0.425325f);
    normalTable[ 46] = Vector3(-0.442863f, 0.238856f, -0.864188f);
    normalTable[ 47] = Vector3(-0.587785f, 0.425325f, -0.688191f);
    normalTable[ 48] = Vector3(-0.309017f, 0.500000f, -0.809017f);
    normalTable[ 49] = Vector3(-0.147621f, 0.716567f, -0.681718f);
    normalTable[ 50] = Vector3(-0.425325f, 0.688191f, -0.587785f);
    normalTable[ 51] = Vector3(-0.295242f, 0.000000f, -0.955423f);
    normalTable[ 52] = Vector3(0.000000f, 0.000000f, -1.000000f);
    normalTable[ 53] = Vector3(-0.162460f, 0.262866f, -0.951056f);
    normalTable[ 54] = Vector3(0.525731f, 0.000000f, -0.850651f);
    normalTable[ 55] = Vector3(0.295242f, 0.000000f, -0.955423f);
    normalTable[ 56] = Vector3(0.442863f, 0.238856f, -0.864188f);
    normalTable[ 57] = Vector3(0.162460f, 0.262866f, -0.951056f);
    normalTable[ 58] = Vector3(0.309017f, 0.500000f, -0.809017f);
    normalTable[ 59] = Vector3(0.147621f, 0.716567f, -0.681718f);
    normalTable[ 60] = Vector3(0.000000f, 0.525731f, -0.850651f);
    normalTable[ 61] = Vector3(-0.442863f, -0.238856f, -0.864188f);
    normalTable[ 62] = Vector3(-0.309017f, -0.500000f, -0.809017f);
    normalTable[ 63] = Vector3(-0.162460f, -0.262866f, -0.951056f);
    normalTable[ 64] = Vector3(0.000000f, -0.850651f, -0.525731f);
    normalTable[ 65] = Vector3(-0.147621f, -0.716567f, -0.681718f);
    normalTable[ 66] = Vector3(0.147621f, -0.716567f, -0.681718f);
    normalTable[ 67] = Vector3(0.000000f, -0.525731f, -0.850651f);
    normalTable[ 68] = Vector3(0.309017f, -0.500000f, -0.809017f);
    normalTable[ 69] = Vector3(0.442863f, -0.238856f, -0.864188f);
    normalTable[ 70] = Vector3(0.162460f, -0.262866f, -0.951056f);
    normalTable[ 71] = Vector3(-0.716567f, -0.681718f, -0.147621f);
    normalTable[ 72] = Vector3(-0.500000f, -0.809017f, -0.309017f);
    normalTable[ 73] = Vector3(-0.688191f, -0.587785f, -0.425325f);
    normalTable[ 74] = Vector3(-0.238856f, -0.864188f, -0.442863f);
    normalTable[ 75] = Vector3(-0.425325f, -0.688191f, -0.587785f);
    normalTable[ 76] = Vector3(-0.587785f, -0.425325f, -0.688191f);
    normalTable[ 77] = Vector3(-0.716567f, -0.681718f, 0.147621f);
    normalTable[ 78] = Vector3(-0.500000f, -0.809017f, 0.309017f);
    normalTable[ 79] = Vector3(-0.525731f, -0.850651f, 0.000000f);
    normalTable[ 80] = Vector3(0.000000f, -0.850651f, 0.525731f);
    normalTable[ 81] = Vector3(-0.238856f, -0.864188f, 0.442863f);
    normalTable[ 82] = Vector3(0.000000f, -0.955423f, 0.295242f);
    normalTable[ 83] = Vector3(-0.262866f, -0.951056f, 0.162460f);
    normalTable[ 84] = Vector3(0.000000f, -1.000000f, 0.000000f);
    normalTable[ 85] = Vector3(0.000000f, -0.955423f, -0.295242f);
    normalTable[ 86] = Vector3(-0.262866f, -0.951056f, -0.162460f);
    normalTable[ 87] = Vector3(0.238856f, -0.864188f, 0.442863f);
    normalTable[ 88] = Vector3(0.500000f, -0.809017f, 0.309017f);
    normalTable[ 89] = Vector3(0.262866f, -0.951056f, 0.162460f);
    normalTable[ 90] = Vector3(0.850651f, -0.525731f, 0.000000f);
    normalTable[ 91] = Vector3(0.716567f, -0.681718f, 0.147621f);
    normalTable[ 92] = Vector3(0.716567f, -0.681718f, -0.147621f);
    normalTable[ 93] = Vector3(0.525731f, -0.850651f, 0.000000f);
    normalTable[ 94] = Vector3(0.500000f, -0.809017f, -0.309017f);
    normalTable[ 95] = Vector3(0.238856f, -0.864188f, -0.442863f);
    normalTable[ 96] = Vector3(0.262866f, -0.951056f, -0.162460f);
    normalTable[ 97] = Vector3(0.864188f, -0.442863f, -0.238856f);
    normalTable[ 98] = Vector3(0.809017f, -0.309017f, -0.500000f);
    normalTable[ 99] = Vector3(0.688191f, -0.587785f, -0.425325f);
    normalTable[100] = Vector3(0.681718f, -0.147621f, -0.716567f);
    normalTable[101] = Vector3(0.587785f, -0.425325f, -0.688191f);
    normalTable[102] = Vector3(0.425325f, -0.688191f, -0.587785f);
    normalTable[103] = Vector3(0.955423f, -0.295242f, 0.000000f);
    normalTable[104] = Vector3(1.000000f, 0.000000f, 0.000000f);
    normalTable[105] = Vector3(0.951056f, -0.162460f, -0.262866f);
    normalTable[106] = Vector3(0.850651f, 0.525731f, 0.000000f);
    normalTable[107] = Vector3(0.955423f, 0.295242f, 0.000000f);
    normalTable[108] = Vector3(0.864188f, 0.442863f, -0.238856f);
    normalTable[109] = Vector3(0.951056f, 0.162460f, -0.262866f);
    normalTable[110] = Vector3(0.809017f, 0.309017f, -0.500000f);
    normalTable[111] = Vector3(0.681718f, 0.147621f, -0.716567f);
    normalTable[112] = Vector3(0.850651f, 0.000000f, -0.525731f);
    normalTable[113] = Vector3(0.864188f, -0.442863f, 0.238856f);
    normalTable[114] = Vector3(0.809017f, -0.309017f, 0.500000f);
    normalTable[115] = Vector3(0.951056f, -0.162460f, 0.262866f);
    normalTable[116] = Vector3(0.525731f, 0.000000f, 0.850651f);
    normalTable[117] = Vector3(0.681718f, -0.147621f, 0.716567f);
    normalTable[118] = Vector3(0.681718f, 0.147621f, 0.716567f);
    normalTable[119] = Vector3(0.850651f, 0.000000f, 0.525731f);
    normalTable[120] = Vector3(0.809017f, 0.309017f, 0.500000f);
    normalTable[121] = Vector3(0.864188f, 0.442863f, 0.238856f);
    normalTable[122] = Vector3(0.951056f, 0.162460f, 0.262866f);
    normalTable[123] = Vector3(0.442863f, 0.238856f, 0.864188f);
    normalTable[124] = Vector3(0.309017f, 0.500000f, 0.809017f);
    normalTable[125] = Vector3(0.587785f, 0.425325f, 0.688191f);
    normalTable[126] = Vector3(0.147621f, 0.716567f, 0.681718f);
    normalTable[127] = Vector3(0.238856f, 0.864188f, 0.442863f);
    normalTable[128] = Vector3(0.425325f, 0.688191f, 0.587785f);
    normalTable[129] = Vector3(0.500000f, 0.809017f, 0.309017f);
    normalTable[130] = Vector3(0.716567f, 0.681718f, 0.147621f);
    normalTable[131] = Vector3(0.688191f, 0.587785f, 0.425325f);
    normalTable[132] = Vector3(0.262866f, 0.951056f, 0.162460f);
    normalTable[133] = Vector3(0.238856f, 0.864188f, -0.442863f);
    normalTable[134] = Vector3(0.262866f, 0.951056f, -0.162460f);
    normalTable[135] = Vector3(0.500000f, 0.809017f, -0.309017f);
    normalTable[136] = Vector3(0.716567f, 0.681718f, -0.147621f);
    normalTable[137] = Vector3(0.525731f, 0.850651f, 0.000000f);
    normalTable[138] = Vector3(0.688191f, 0.587785f, -0.425325f);
    normalTable[139] = Vector3(0.425325f, 0.688191f, -0.587785f);
    normalTable[140] = Vector3(0.587785f, 0.425325f, -0.688191f);
    normalTable[141] = Vector3(-0.295242f, 0.000000f, 0.955423f);
    normalTable[142] = Vector3(-0.162460f, 0.262866f, 0.951056f);
    normalTable[143] = Vector3(0.000000f, 0.000000f, 1.000000f);
    normalTable[144] = Vector3(0.000000f, 0.525731f, 0.850651f);
    normalTable[145] = Vector3(0.295242f, 0.000000f, 0.955423f);
    normalTable[146] = Vector3(0.162460f, 0.262866f, 0.951056f);
    normalTable[147] = Vector3(-0.442863f, -0.238856f, 0.864188f);
    normalTable[148] = Vector3(-0.162460f, -0.262866f, 0.951056f);
    normalTable[149] = Vector3(-0.309017f, -0.500000f, 0.809017f);
    normalTable[150] = Vector3(0.442863f, -0.238856f, 0.864188f);
    normalTable[151] = Vector3(0.162460f, -0.262866f, 0.951056f);
    normalTable[152] = Vector3(0.309017f, -0.500000f, 0.809017f);
    normalTable[153] = Vector3(-0.147621f, -0.716567f, 0.681718f);
    normalTable[154] = Vector3(0.147621f, -0.716567f, 0.681718f);
    normalTable[155] = Vector3(0.000000f, -0.525731f, 0.850651f);
    normalTable[156] = Vector3(-0.587785f, -0.425325f, 0.688191f);
    normalTable[157] = Vector3(-0.425325f, -0.688191f, 0.587785f);
    normalTable[158] = Vector3(-0.688191f, -0.587785f, 0.425325f);
    normalTable[159] = Vector3(0.688191f, -0.587785f, 0.425325f);
    normalTable[160] = Vector3(0.425325f, -0.688191f, 0.587785f);
    normalTable[161] = Vector3(0.587785f, -0.425325f, 0.688191f);
}

}
