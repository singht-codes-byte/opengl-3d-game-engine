#ifndef OBJ_LOADER_H_INCLUDED
#define OBJ_LOADER_H_INCLUDED

#include <glm/glm.hpp>
#include <vector>
#include <string>
#include <map>
#include <fstream>

struct OBJIndex
{
    unsigned int vertexIndex;
    unsigned int uvIndex;
    unsigned int normalIndex;

    bool operator<(const OBJIndex& r) const { return vertexIndex < r.vertexIndex; }
};

struct MatInfo
{
    std::string sKdTexFile;
    glm::vec3 ambient{ 1.0f,1.0f,1.0f };
    glm::vec3 diffuse{ 1.0f, 1.0f, 1.0f };
    glm::vec3 specular{ 1.0f, 1.0f, 1.0f };
    float shininess{ 50.0f };
};

class IndexedModel
{
public:
    std::vector<glm::vec3> positions;
    std::vector<glm::vec2> texCoords;
    std::vector<glm::vec3> normals;
    std::vector<unsigned int> indices;

    MatInfo matinfo;

    void CalcNormals();
};

class MTLFile;
class OBJFile;
class OBJModel
{
public:
    std::string Name;
    std::vector<OBJIndex> OBJIndices;
    std::vector<glm::vec3> vertices;
    std::vector<glm::vec2> uvs;
    std::vector<glm::vec3> normals;
    bool hasUVs;
    bool hasNormals;

    MatInfo matinfo;

    OBJModel(const std::string& name, OBJFile* pObjReader, MTLFile* pMTLReader);

    void fixOBJIndices(unsigned int voff, unsigned int toff, unsigned int noff);
    IndexedModel ToIndexedModel();
private:
    unsigned int FindLastVertexIndex(const std::vector<OBJIndex*>& indexLookup, const OBJIndex* currentIndex, const IndexedModel& result);
    void CreateOBJFace(const std::string& line);

    OBJIndex ParseOBJIndex(const std::string& token, bool* hasUVs, bool* hasNormals);
};

class MTLFile
{
public:
    MTLFile(const std::string& fileName);
    bool GetMatInfo(const std::string& sMat, MatInfo& matinfo);
private:
    std::map<std::string, MatInfo> materialMap;
};

class OBJFile
{
public:
    OBJFile(const std::string& fileName);
    ~OBJFile();
    std::string& getnextline();
    bool checknextline();
public:
    std::vector<OBJModel*> objModelList;
private:
    std::vector<std::string> fileSS;
    unsigned int lindex;
    MTLFile* mtlH;
};

#endif // OBJ_LOADER_H_INCLUDED
