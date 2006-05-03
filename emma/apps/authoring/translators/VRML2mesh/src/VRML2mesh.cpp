#include <vrmllib/nodes.h>
#include <vrmllib/file.h>

#include <Ogre.h>
#include <OgreDefaultHardwareBufferManager.h>

using namespace Ogre;
using namespace vrmllib;

LogManager* logMgr;
Math* mth;
MaterialManager* matMgr;
SkeletonManager* skelMgr;
MeshSerializer* meshSerializer;
MaterialSerializer* materialSerializer;
SkeletonSerializer* skeletonSerializer;
DefaultHardwareBufferManager *bufferManager;
ResourceGroupManager* rgm;
MeshManager* meshMgr;

AxisAlignedBox bounds;
int totalTriangles = 0;

// CFM - This allows you to generate a file with the normals and faces flipped
//#define VIEW_BACK_SIDE

struct vertex {
	int pos, tc, normal, colour;

	bool operator<(const vertex &v) const {
		if (pos < v.pos) return true;
		if (pos > v.pos) return false;
		if (normal < v.normal) return true;
		if (normal > v.normal) return false;
		if (tc < v.tc) return true;
		if (tc > v.tc) return false;
		return colour < v.colour;
	}
};

// VRML face
struct face {
	std::vector<int> indices;
};

// OGRE face
struct triangle {
	int vertices[3];
};

typedef std::vector<Vector3> Vec3Vec;
typedef std::vector<vertex> VertVec;
typedef std::vector<face> FaceVec;
typedef std::vector<triangle> TriVec;
typedef std::vector<int> IntVec;
typedef std::map<vertex, int> VertMap;

// traverse the scene graph looking for Shapes
void parseFile(Mesh *, const vrmllib::file &);
void parseNode(Mesh *, const vrmllib::node *, Matrix4 = Matrix4::IDENTITY);

// generate a SubMesh from a Shape
void parseShape(Mesh *, const Shape *, Matrix4);

	// helpers:
	Ogre::MaterialPtr parseMaterial(const Appearance *, const String &name);
	void parseFaces(FaceVec &, const IndexedFaceSet *);
	void triangulateAndExpand(TriVec &, VertVec &, const FaceVec &, const Shape *);
	void copyToSubMesh(SubMesh *, const TriVec &, const VertVec &, const Shape *, const Matrix4 &);

// get the array index for a VRML vertex property
int getIndex(const IntVec &coordIndex, const IntVec &, bool perVertex, int facenr, int vertnr);

// used by findName*
typedef std::map<const vrmllib::node *, String> NameMap;
NameMap gNameMap;

// find name of DEFined node
const String *findName(const vrmllib::node *n);
const String *findNameRecursive(const vrmllib::node *n);

String gBaseName; // base name of the input file (no path or extension)

// conversion functions:
inline Vector3 vec(const vrmllib::vec3 &v) { return Vector3(v.x, v.y, v.z); }
inline ColourValue col(const vrmllib::col3 &c) { return ColourValue(c.r, c.g, c.b); }
inline void copyVec(Real *d, const Vector3 &s) { d[0] = s.x; d[1] = s.y; d[2] = s.z; }
inline void copyVec(Real *d, const vec2 &s) { d[0] = s.x; d[1] = s.y; }

Matrix4 transMat(vrmllib::vec3, bool inverse = false);
Matrix4 scaleMat(vrmllib::vec3, bool inverse = false);
Matrix4 rotMat(vrmllib::rot, bool inverse = false);

int main(int argc, char **argv)
{
try
{
	String inname, outname, outmatname, path;

	if (argc != 2 && argc != 3)
		throw
			"Wrong number of arguments.\n"
			"	Usage: VRML2mesh <input vrml file> [output mesh file]";

	inname = argv[1];

	// get base name
	gBaseName = inname;
	size_t p = gBaseName.find_last_of("/\\");
	if (p != gBaseName.npos) {
		path.assign(gBaseName, 0, p+1);
		gBaseName.erase(0, p+1);
	}
	p = gBaseName.rfind('.');
	if (p != gBaseName.npos)
		gBaseName.erase(p);

	if (argc >= 3)
		outname = argv[2];
	else
		outname = path + gBaseName + ".mesh";

	if (argc >= 4)
		outmatname = argv[3];
	else
		outmatname = path + gBaseName + ".material";

    logMgr = new LogManager();
	logMgr->createLog("OgreMeshUpgrade.log", true);
    rgm = new ResourceGroupManager();
    mth = new Math();
    matMgr = new MaterialManager();
    matMgr->initialise();
    skelMgr = new SkeletonManager();
    meshSerializer = new MeshSerializer();
    materialSerializer = new MaterialSerializer();
    skeletonSerializer = new SkeletonSerializer();
    bufferManager = new DefaultHardwareBufferManager(); // needed because we don't have a rendersystem
    meshMgr = new MeshManager();
	meshMgr->setBoundsPaddingFactor(0.0f);

	logMgr->createLog(path + "VRML2mesh.log");

	MeshPtr mesh = meshMgr->createManual("conversionTarget", 
								ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

	try {
		logMgr->logMessage("Reading " + inname);

		// read VRML file
		std::ifstream infile(inname.c_str());
		if (!infile.is_open())
			throw "failed to open input file";

		vrmllib::file vfile(infile);
		logMgr->logMessage("Finished parsing VRML file");

		// populate name map
		for (vrmllib::file::defs_t::iterator i=vfile.defs.begin(), e=vfile.defs.end(); i!=e; ++i)
			gNameMap[i->second] = i->first;

		// search from SubMeshes
		parseFile(mesh.getPointer(), vfile);

		mesh->_setBounds(bounds);

		if (mesh->getNumSubMeshes() == 0)
			throw "No SubMeshes were generated, aborting.";

		logMgr->logMessage("Exporting Mesh");
		meshSerializer->exportMesh(mesh.getPointer(), outname);

		logMgr->logMessage("Exporting Materials");
		materialSerializer->exportQueued(outmatname);

		std::stringstream ss;
		ss << "Done, total triangles generated: " << totalTriangles;
		logMgr->logMessage(ss.str());
	}
	catch (const char *e) {
		logMgr->logMessage(LML_NORMAL, String("Error: ") + e);
		return 1;
	}
	catch (std::exception &e) {
		logMgr->logMessage(LML_NORMAL, String("Exception: ") + e.what());
		return 1;
	}
	catch (Exception &e) {
		logMgr->logMessage("Exception: " + e.getFullDescription());
		return 1;
	}
}
catch (Exception &e) {
	std::cerr << "Exception: " << e.getFullDescription() << std::endl;
	return 1;
}
catch (const char *e) {
	std::cerr << e << std::endl;
	return 1;
}
}

void parseFile(Mesh *mesh, const vrmllib::file &file)
{
	for (vrmllib::file::roots_t::const_iterator i=file.roots.begin(), e=file.roots.end(); i!=e; ++i)
		parseNode(mesh, *i);
}

void parseNode(Mesh *mesh, const vrmllib::node *n, Matrix4 m)
{
	if (const Transform *tr = dynamic_cast<const Transform *>(n)) {
		// TODO: handle center, scaleOrientation

		Matrix4 trans;
		trans.makeTrans(vec(tr->translation));

		Matrix4 scale = Matrix4::IDENTITY;
		scale[0][0] = tr->scale.x;
		scale[1][1] = tr->scale.y;
		scale[2][2] = tr->scale.z;

		Matrix3 rot3;
		rot3.FromAxisAngle(vec(tr->rotation.vector), Radian(tr->rotation.radians));
		Matrix4 rot = Matrix4::IDENTITY;
		rot = rot3;

		m = m * transMat(tr->translation) * transMat(tr->center)
			* rotMat(tr->rotation) * rotMat(tr->scaleOrientation) * scaleMat(tr->scale)
			* rotMat(tr->scaleOrientation, true) * transMat(tr->center, true);
	}

	if (const grouping_node *gn = dynamic_cast<const grouping_node *>(n)) {
		for (std::vector<vrmllib::node *>::const_iterator
			i=gn->children.begin(), e=gn->children.end(); i!=e; ++i)
				parseNode(mesh, *i, m);

	} else if (const Shape *sh = dynamic_cast<const Shape *>(n))
		parseShape(mesh, sh, m);
}

void parseShape(Mesh *mesh, const Shape *sh, Matrix4 mat)
{
try
{
	logMgr->logMessage("Found a Shape...");

	IndexedFaceSet *ifs = dynamic_cast<IndexedFaceSet *>(sh->geometry);
	if (!ifs)
		throw "Geometry was not an IndexedFaceSet, keep looking";

	Coordinate *coord = dynamic_cast<Coordinate *>(ifs->coord);
	if (!coord)
		throw "Invalid Coordinate node";
	if (coord->point.empty())
		throw "No coordinates found, ignoring this Shape";

	SubMesh *sub;
	if (const String *name = findNameRecursive(sh)) {
		logMgr->logMessage("Creating SubMesh: " + *name);
		sub = mesh->createSubMesh(*name);
	} else {
		logMgr->logMessage("Creating unnamed SubMesh");
		sub = mesh->createSubMesh();
	}

	Appearance *app = dynamic_cast<Appearance *>(sh->appearance);
	TextureCoordinate *tcs = dynamic_cast<TextureCoordinate *>(ifs->texCoord);
	Normal *norm = dynamic_cast<Normal *>(ifs->normal);
	Color *color = dynamic_cast<Color *>(ifs->color);

	String message = "Found: geometry";
	if (tcs)
		message += ", texcoords";
	if (norm)
		message += ", normals";
	if (color)
		message += ", colours";
	logMgr->logMessage(message);

	if (!tcs && !norm && !color)
		logMgr->logMessage("Warning: OGRE will refuse to render SubMeshes that have neither\n"
			"\ttexture coordinates, normals or vertex colours.");

	if (!norm) {
		logMgr->logMessage("Warning: No normals found.\n"
			"\tVRML dictates that normals should be generated, but this program\n"
			"\tdoes not do so. If you want the resulting mesh to contain normals,\n"
			"\tmake sure they are exported.");
	}

	// process material
	static std::map<Appearance *, Ogre::MaterialPtr> matMap;

	Ogre::MaterialPtr material = matMap[app];
	if (!material.isNull() && app) {
		logMgr->logMessage("Using material " + material->getName());
		sub->setMaterialName(material->getName());
	} else {
		String matName;
		const String *mn;
		if (mn = findName(app))
			matName = *mn;
		else if (app && (mn = findName(app->material))) {
			static std::map<String, int> postfix;
			std::stringstream ss;
			int &num = postfix[*mn];
			ss << *mn << '/' << num++;
			matName = ss.str();
		} else {
			if (mn = findNameRecursive(sh)) {
				matName = *mn;
				matName += "_M";
			}
			else if (mn = findNameRecursive(ifs)) {
				matName = *mn;
				matName += "_M";
			}
			else {
				static int matNum;
				std::stringstream ss;
				ss << gBaseName << '/' << matNum++;
				matName = ss.str();
			}
			logMgr->logMessage("No material name found, using " + matName);
		}
		logMgr->logMessage("Reading material " + matName);

		material = parseMaterial(app, matName);
		materialSerializer->queueForExport (material);
		sub->setMaterialName(matName);
	}

	FaceVec faces;
	parseFaces(faces, ifs);

	VertVec vertices;
	TriVec triangles;

	logMgr->logMessage("Processing geometry...");
	triangulateAndExpand(triangles, vertices, faces, sh);

	copyToSubMesh(sub, triangles, vertices, sh, mat);

	logMgr->logMessage("Done with this SubMesh.");
}
catch (const char *e) {
	logMgr->logMessage(e);
}
}

void copyToSubMesh(SubMesh *sub, const TriVec &triangles, const VertVec &vertices,
	const Shape *sh, const Matrix4 &mat)
{
	IndexedFaceSet *ifs = dynamic_cast<IndexedFaceSet *>(sh->geometry);
	Coordinate *coord = dynamic_cast<Coordinate *>(ifs->coord);
	TextureCoordinate *tcs = dynamic_cast<TextureCoordinate *>(ifs->texCoord);
	Normal *norm = dynamic_cast<Normal *>(ifs->normal);
	Color *color = dynamic_cast<Color *>(ifs->color);

	// get the texture matrix
	Matrix4 texmat = Matrix4::IDENTITY;
	bool havetexmat = false;

	if (sh && sh->appearance && sh->appearance) {
		Appearance* app = dynamic_cast<Appearance*>(sh->appearance);
		if (app) {
			TextureTransform* tt = dynamic_cast<TextureTransform*>(app->textureTransform);

			if (tt) {
				vec3 trans(tt->translation.x,tt->translation.y,0);
				vec3 scale(tt->scale.x,tt->scale.y,1);
				rot rotation(0,0,1,tt->rotation);
				vec3 center(tt->center.x,tt->center.y,0);

				texmat = transMat(center, true);
				texmat = texmat * scaleMat(scale);
				texmat = texmat * rotMat(rotation);
				texmat = texmat * transMat(center);
				texmat = texmat * transMat(trans);
				havetexmat = true;
			}
		}
	}

	int nvertices = (int) vertices.size();
	int nfaces = (int) triangles.size();

	std::stringstream ss;
	ss << "Triangles in this submesh: " << nfaces;
	logMgr->logMessage(ss.str());
	totalTriangles += nfaces;

	sub->useSharedVertices = false;

	Matrix3 normMat;
	mat.extract3x3Matrix(normMat);
	normMat = normMat.Inverse().Transpose();

	// get pointers
	sub->indexData->indexStart = 0;
	sub->indexData->indexCount = nfaces*3;
    sub->indexData->indexBuffer = 
		bufferManager->
			createIndexBuffer(HardwareIndexBuffer::IT_32BIT, //TODO IT_16BIT
				sub->indexData->indexCount,
				HardwareBuffer::HBU_STATIC_WRITE_ONLY);

	unsigned int* pIdx = static_cast<unsigned int*>(
		sub->indexData->indexBuffer->lock(0,
			sub->indexData->indexBuffer->getSizeInBytes(),
			HardwareBuffer::HBL_DISCARD) );

	sub->vertexData = new VertexData();
	sub->vertexData->vertexStart = 0;
	sub->vertexData->vertexCount = nvertices;

	size_t normalOffset = 3;
	size_t tcOffset = 3;
	size_t colorOffset = 3;
	size_t eltsPerVertex = 3;

	size_t offset = 0;
	sub->vertexData->vertexDeclaration->addElement(0, offset, VET_FLOAT3, VES_POSITION, 0 );
	offset += VertexElement::getTypeSize(VET_FLOAT3);

	if (norm != NULL) {
		normalOffset = offset / sizeof(float);
		sub->vertexData->vertexDeclaration->addElement(0, offset, VET_FLOAT3, VES_NORMAL, 0 );
		offset += VertexElement::getTypeSize(VET_FLOAT3);
	}

	if (tcs != NULL) {
		tcOffset = offset / sizeof(float);
		sub->vertexData->vertexDeclaration->addElement(0, offset, VET_FLOAT2, VES_TEXTURE_COORDINATES, 0 );
		offset += VertexElement::getTypeSize(VET_FLOAT2);
	}

	if (color != NULL) {
		colorOffset = offset / sizeof(float);
		sub->vertexData->vertexDeclaration->addElement(0, offset, VET_COLOUR, VES_DIFFUSE, 0 );
		offset += VertexElement::getTypeSize(VET_COLOUR);
	}

	eltsPerVertex = offset / sizeof(float);

	HardwareVertexBufferSharedPtr	vertexBuf = 
        bufferManager->createVertexBuffer(
            sub->vertexData->vertexDeclaration->getVertexSize(0),
            sub->vertexData->vertexCount, 
            HardwareBuffer::HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE);

    sub->vertexData->vertexBufferBinding->setBinding(0, vertexBuf);

	float* pVertex = static_cast<float*>( 
					vertexBuf->lock(HardwareBuffer::HBL_DISCARD) );

	// populate index list
	for (int i=0; i!=nfaces; ++i) {
		unsigned int *f = pIdx + i*3;
		f[0] = triangles[i].vertices[0];
		f[1] = triangles[i].vertices[1];
		f[2] = triangles[i].vertices[2];
	}

	// populate vertex arrays
	for (int i=0; i!=nvertices; ++i) {
		const vertex &v = vertices[i];
		size_t off = eltsPerVertex*i;

		Vector3 posvec(mat * vec(coord->point[v.pos]));

		bounds.merge(posvec);

		copyVec(pVertex+off, posvec);

		if (norm) {
			Vector3 t = normMat * vec(norm->vector[v.normal]);

			// CFM - flip the normals to see the other side of the triangles
#ifdef VIEW_BACK_SIDE
			t = -t;
#endif
			t.normalise();
			copyVec(pVertex+off+normalOffset, t);
		}
		if (tcs) {
			if (havetexmat) {
				vec3 v3(tcs->point[v.tc].x, tcs->point[v.tc].y, 0);
				Vector3 t = texmat * vec(v3);
				vec2 v2(t.x,t.y);
				copyVec(pVertex+off+tcOffset, v2);
			}
			else 
				copyVec(pVertex+off+tcOffset, tcs->point[v.tc]);
		}
		if (color) {
			col3 c = color->color[v.colour];
			ColourValue cv(c.r, c.g, c.b);
			pVertex[off+colorOffset] = cv.getAsARGB();
		}
	}

	sub->indexData->indexBuffer->unlock();
	vertexBuf->unlock();
}

void triangulateAndExpand(TriVec &triangles, VertVec &vertices, const FaceVec &faces, const Shape *sh)
{
	IndexedFaceSet *ifs = dynamic_cast<IndexedFaceSet *>(sh->geometry);
	Coordinate *coord = dynamic_cast<Coordinate *>(ifs->coord);
	TextureCoordinate *tcs = dynamic_cast<TextureCoordinate *>(ifs->texCoord);
	Normal *norm = dynamic_cast<Normal *>(ifs->normal);
	Color *color = dynamic_cast<Color *>(ifs->color);

	VertMap vertexMap;

	// triangulate and expand vertices
	for (FaceVec::const_iterator f=faces.begin(), e=faces.end(); f!=e; ++f) {
		int faceNr = f - faces.begin();
		int triVertNr = 0;
		int triVerts[2] = { -1, -1 };
		for (IntVec::const_iterator i = f->indices.begin(), e=f->indices.end(); i!=e; ++i, ++triVertNr) {
			int triVertNr = i - f->indices.begin();
			int index = *i;

			vertex vert;

			// get full indices for vertex data
			vert.pos = ifs->coordIndex[index];
			vert.normal = norm ? getIndex(ifs->coordIndex, ifs->normalIndex,
				ifs->normalPerVertex, faceNr, index) : 0;
			vert.colour = color ? getIndex(ifs->coordIndex, ifs->colorIndex,
				ifs->colorPerVertex, faceNr, index) : 0;
			vert.tc = tcs ? getIndex(ifs->coordIndex, ifs->texCoordIndex,
				true, faceNr, index) : 0;

			// avoid duplication
			int nvert = (int) vertexMap.size();
			int &vpos = vertexMap[vert];
			if (nvert != vertexMap.size()) {
				vpos = (int) vertices.size();
				vertices.push_back(vert);
			}

			// emit triangle (maybe)
			if (triVertNr == 0)
				triVerts[0] = vpos;
			else if (triVertNr == 1)
				triVerts[1] = vpos;
			else {
				triangle t;
				t.vertices[0] = triVerts[0];
				t.vertices[1] = triVerts[1];
				t.vertices[2] = vpos;

				// CFM - flip the winding to see the other side of the triangles
#ifdef VIEW_BACK_SIDE
				if (ifs->ccw)
#else
				if (!ifs->ccw)
#endif
					std::swap(t.vertices[1], t.vertices[2]);

				triangles.push_back(t);

				triVerts[1] = vpos;
			}
		}
	}
}

int getIndex(const IntVec &coordIndex, const IntVec &vec, bool perVertex, int facenr, int index)
{
	if (!perVertex) {
		if (!vec.empty())
			return vec[facenr];
		else
			return facenr;
	} else {
		if (!vec.empty())
			return vec[index];
		else
			return coordIndex[index];
	}
}

const String *findName(const vrmllib::node *n)
{
	NameMap::const_iterator i = gNameMap.find(n);
	if (i == gNameMap.end())
		return 0;
	else
		return &i->second;
}

const String *findNameRecursive(const vrmllib::node *n)
{
	if (const String *name = findName(n))
		return name;
	else if (n->parent)
		return findNameRecursive(n->parent);
	else
		return 0;
}

void parseFaces(FaceVec &faces, const IndexedFaceSet *ifs)
{
	face f;
	for (IntVec::const_iterator i=ifs->coordIndex.begin(), e=ifs->coordIndex.end(); i!=e; ++i) {
		if (*i == -1) {
			faces.resize(faces.size()+1);
			faces.back().indices.swap(f.indices);
		} else
			f.indices.push_back(i - ifs->coordIndex.begin());
	}
	if (!f.indices.empty()) {
		faces.resize(faces.size()+1);
		faces.back().indices.swap(f.indices);
	}
}

Ogre::MaterialPtr parseMaterial(const Appearance *app, const String &name)
{
	vrmllib::Material *vm = app ? dynamic_cast<vrmllib::Material *>(app->material) : 0;
	if (!vm)
		return matMgr->create(name, ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

	vrmllib::ImageTexture *texture = app ? dynamic_cast<vrmllib::ImageTexture *>(app->texture) : 0;

	Ogre::MaterialPtr m = matMgr->create(name, 
        ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

	ColourValue diffuse = texture ? ColourValue::White : col(vm->diffuseColor);
		// diffuse colour is unused by VRML when a texture is avaliable,
		// set to white to give the same effect in OGRE

	ColourValue a = diffuse;
	a.r *= vm->ambientIntensity;
	a.g *= vm->ambientIntensity;
	a.b *= vm->ambientIntensity;
	m->setAmbient(a);
	m->setDiffuse(diffuse);
	m->setSelfIllumination(col(vm->emissiveColor));
	m->setShininess(vm->shininess);
	m->setSpecular(col(vm->specularColor));

	m->setLightingEnabled(app != NULL);

	if (texture && !texture->url.empty()) {
		String texName = texture->url.front();
		size_t p = texName.find_last_of("/\\");
		if (p != texName.npos) {
			logMgr->logMessage("Stripping path from texture " + texName);
			texName.erase(0, p+1);
		}

		logMgr->logMessage("Adding texture layer for " + texName);

		Ogre::TextureUnitState *l = m->getTechnique(0)->getPass(0)->createTextureUnitState(texName);
		l->setTextureAddressingMode(texture->repeatS ?
			Ogre::TextureUnitState::TAM_WRAP : Ogre::TextureUnitState::TAM_CLAMP);
	}

	return m;
}

Matrix4 transMat(vrmllib::vec3 v, bool inverse)
{
	if (inverse)
		return Matrix4::getTrans(-v.x, -v.y, -v.z);
	else
		return Matrix4::getTrans(v.x, v.y, v.z);
}

Matrix4 scaleMat(vrmllib::vec3 v, bool inverse)
{
	if (inverse)
		return Matrix4::getScale(1/v.x, 1/v.y, 1/v.z);
	else
		return Matrix4::getScale(v.x, v.y, v.z);
}

Matrix4 rotMat(vrmllib::rot r, bool inverse)
{
	Matrix3 rot3;
	rot3.FromAxisAngle(vec(r.vector), Radian(inverse ? -r.radians : r.radians));
	Matrix4 rot = Matrix4::IDENTITY;
	rot = rot3;
	return rot;
}
