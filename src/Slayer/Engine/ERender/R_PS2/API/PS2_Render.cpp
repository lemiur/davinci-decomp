// Line table: ps2_vu0.h, R_PS2.h


























// UNWRITTEN: void TIF_Render_Implement::ResetMaterial()
// {

// }








// UNWRITTEN: void TIF_Render_Implement::SetRenderMaterial(const TMaterial* pMaterial, int category)
// {


// }




// UNWRITTEN: unsigned char TIF_Render_Implement::ValidateDescriptor(TMaterialDescriptor* descriptor, bool forceValidate)
// {

// }



// UNWRITTEN: void TIF_Render_Implement::ReleaseDescriptor(TMaterialDescriptor* descriptor)
// {

// }



// UNWRITTEN: TMaterial* TIF_Render_Implement::GetDefaultMaterial(EDefaultMaterial type)
// {


// }




// UNWRITTEN: TMaterial* TIF_Render_Implement::GetDynamicMaterial()
// {

// }




// UNWRITTEN: TMaterialDescriptor* TIF_Render_Implement::GetDefaultDescriptorByIndex(unsigned int type)
// {

// }




// UNWRITTEN: TMaterialDescriptor* TIF_Render_Implement::GetDefaultDescriptor(bool AddBlend, bool Zwrite, bool ZRead, bool Clamp, bool UnLit)
// {

// }




// UNWRITTEN: void TIF_Render_Implement::SetGlobalAmbient(const TRGBA& ambient)
// {

// }




// UNWRITTEN: TRGBA& TIF_Render_Implement::GetGlobalAmbient()
// {

// }




// UNWRITTEN: unsigned char TIF_Render_Implement::SetRenderMesh_MeshAttributes(const TMeshAttributes*, bool) { }


// UNWRITTEN: unsigned char TIF_Render_Implement::SetProjectorLights(TProjectorLight** projectors)
// {



// }

































// UNWRITTEN: void TIF_Render_Implement::SetRenderProcess_VectorInterpolate(TVector4* dFullVectorList, int nVector, float tween, const unsigned short* dClusterRemap, int, const TCompVector* dTarget, TBoundBox& range)
// {
//   int idx;
//   unsigned char* compVec;
//   unsigned int compVecVal;
//   TVector4 decompV;
//   float baseX;
//   float baseY;
//   float baseZ;
//   float dX;
//   float dY;
//   float dZ;
//   TVector4* pVector;




























// }

// UNWRITTEN: void TIF_Render_Implement::SetRenderProcess_VectorInterpolate(TVector4* dFullVectorList, int nVector, float tween, const unsigned short* dClusterRemap, int, const TVector4* dTarget)
// {
//   int idx;
//   TVector4* pVector;











// }



// UNWRITTEN: unsigned char TIF_Render_Implement::SetRender_Vertex(void* handle, void*)
// {



// }

// UNWRITTEN: unsigned char TIF_Render_Implement::SetRender_Vertex(const TRDefVertex& vertex)
// {



// }

// UNWRITTEN: unsigned char TIF_Render_Implement::SetRender_ReferenceValue(TColor reference)
// {



// }



// UNWRITTEN: unsigned char TIF_Render_Implement::SetRender_Mipmap(void** dMipmap, int, bool)
// {





// }




// UNWRITTEN: unsigned char TIF_Render_Implement::SetRender_MipmapFromFrame(int, int) { }













// UNWRITTEN: void TIF_Render_Implement::SetVertexStaining(const TRGBA&, int, const TVector4*) { }






// UNWRITTEN: void TIF_Render_Implement::SetVertexStainingOff() { }




// UNWRITTEN: int TIF_Render_Implement::GetFullScreenBlurMaxStages() { }
// UNWRITTEN: void TIF_Render_Implement::SetFullScreenBlur(int blurStage, float amount, float zoomX, float zoomY, float centerX, float centerY, float rotationRadians)
// {








// }

// UNWRITTEN: void TIF_Render_Implement::PS2_SetAntiAliasing(bool b)
// {

// }




// UNWRITTEN: unsigned char TIF_Render_Implement::Mipmap_GetDim(void* mipmap, int* width, int* height)
// {
//   PS2Surface* texture;


// }








// UNWRITTEN: unsigned char TIF_Render_Implement::SetRenderMesh_MatrixArrayPointer(const TMatrix4* dMatrix, int nMatrix)
// {



// }


// UNWRITTEN: unsigned char TIF_Render_Implement::GetRenderMesh_MatrixArrayPointer(const TMatrix4*& dMatrix, int& nMatrix)
// {



// }




// UNWRITTEN: unsigned char TIF_Render_Implement::SetRenderMesh_MatrixGroup(const unsigned short*, int) { }



// UNWRITTEN: void TIF_Render_Implement::SetRenderMesh_GlobalLights(TVector*, TRGB*, int, TRGBA*) { }


























// UNWRITTEN: unsigned char TIF_Render_Implement::SetRenderMesh_ReflectionPosition_MatrixPointer(const TMatrix4* pMatrix)
// {


// }





// UNWRITTEN: unsigned char TIF_Render_Implement::SetRenderMesh_ReflectionPosition_MatrixIndex(int) { }




// UNWRITTEN: unsigned char TIF_Render_Implement::SetRenderMesh_MaterialUVBias(int, const TVector2*) { }




// UNWRITTEN: unsigned char TIF_Render_Implement::SetRenderMesh_UpdateUVBias(const TRMaterialState&) { }




// UNWRITTEN: unsigned char TIF_Render_Implement::SetRenderMesh_MaterialAmbient(const TRGBA&) { }










// UNWRITTEN: unsigned char TIF_Render_Implement::SetRenderMesh_ShadowState(const TVector4&) { }










// UNWRITTEN: unsigned char TIF_Render_Implement::SetRender_BeginShadowRendering() { }







// UNWRITTEN: void TIF_Render_Implement::SetRender_EndShadowRendering(float) { }






// UNWRITTEN: unsigned char TIF_Render_Implement::Render(void*, unsigned int, int, unsigned int) { }







// UNWRITTEN: unsigned char TIF_Render_Implement::Render(const TRDefIndex& index, unsigned int hints, int, unsigned int)
// {
//   RenderProperty* renderData;
//   TVector* posList;
//   TRFVertex* vertexInfo;
//   TRFVertex_T* vertexInfo_T;
//   unsigned int isTexture;
//   unsigned int primType;
//   unsigned int v_index;
//   TVector* pVector;
//   unsigned int i;
//   unsigned int v_index;
//   TVector* pVector;
//   unsigned int i;
//   unsigned int numQuads;
//   unsigned int indexRemap[4];
//   unsigned int i;
//   unsigned int j;
































































































































// }







// UNWRITTEN: unsigned char TIF_Render_Implement::RenderVertices(TRDefVertex*, unsigned int, unsigned int, int, int, unsigned int) { }




// UNWRITTEN: void TIF_Render_Implement::SetRender_ShadowMapMode(bool, TMatrix4x4*) { }




// UNWRITTEN: unsigned char TIF_Render_Implement::GetRender_ShadowMapMode() { }
















































































































































































































































































// UNWRITTEN: unsigned char TIF_Render_Implement::RenderASCIIString(const TFont* font, const TVector2& position, const char* string, const TColor& color, float scaleX, float scaleY, int nChars, float angle)
// {

// }





// UNWRITTEN: unsigned char TIF_Render_Implement::RenderString(const TFont* font, const TVector2& position, const unsigned char* string, const TColor& color, float scaleX, float scaleY, int nChars, float angle)
// {

// }



// UNWRITTEN: unsigned char TIF_Render_Implement::RenderRectangle(const TRectangle* pRect, bool fill, const TColor& color, bool, float depth, bool)
// {












































// }


// UNWRITTEN: unsigned char TIF_Render_Implement::Render2DTexture(const TTextureVertexInfo& aVertexInfo, const TColor& color, bool, bool)
// {
//   unsigned int stripOrder[4];
//   unsigned int i;















// }

// UNWRITTEN: unsigned char TIF_Render_Implement::Render2DTexture(const TTextureVertexIntInfo& aVertexInfo, const TColor& color)
// {
//   unsigned int stripOrder[4];
//   unsigned int i;













// }


// UNWRITTEN: void TIF_Render_Implement::EnableSkinMeshRender(unsigned int enable)
// {












// }

// UNWRITTEN: void TIF_Render_Implement::EnablMeshClipping(unsigned int enable)
// {


// }




// UNWRITTEN: void TIF_Render_Implement::SetBloomEnable(bool isEnabled)
// {

// }

// UNWRITTEN: void TIF_Render_Implement::SetBloomParams(float red, float green, float blue, float cutOffThreshold, unsigned char bloomScale)
// {



// }

// UNWRITTEN: void TIF_Render_Implement::SetBloomType(int bloomType)
// {

// }




// UNWRITTEN: void TIF_Render_Implement::SetDepthBlurEnable(bool isEnabled)
// {

// }

// UNWRITTEN: void TIF_Render_Implement::SetDepthBlurParams(int blurFlags, float fadeNear, float fadeFar, float power)
// {

// }




// UNWRITTEN: void TIF_Render_Implement::SetHeatHazeEnable(bool isEnabled)
// {

// }

// UNWRITTEN: void TIF_Render_Implement::SetHeatHazeParams(float amplitudeX, float amplitudeY, float displacement, float tickScale, float velocityX, float velocityY)
// {

// }




// UNWRITTEN: void TIF_Render_Implement::SetFoggingEnable(bool isEnabled)
// {

// }


// UNWRITTEN: void TIF_Render_Implement::SetFoggingParams(float nearDistance, float farDistance, float red, float green, float blue, float fogDensity, bool bIncludeAlpha, bool bIncludeFarthest, void* hTexture)
// {

// }





// UNWRITTEN: void TIF_Render_Implement::SetWipeEnable(bool isEnabled)
// {

// }

// UNWRITTEN: void TIF_Render_Implement::SetWipeParams(int direction, float durationSeconds)
// {

// }




// UNWRITTEN: void TIF_Render_Implement::SetXFadeEnable(bool isEnabled)
// {

// }

// UNWRITTEN: void TIF_Render_Implement::SetXFadeParams(float durationSeconds)
// {

// }




// UNWRITTEN: void TIF_Render_Implement::SetFeedbackEnable(bool isEnabled)
// {

// }

// UNWRITTEN: void TIF_Render_Implement::SetFeedbackParams(float scale)
// {

// }







// UNWRITTEN: void TIF_Render_Implement::SetLocalFeedbackEnable(bool) { }




// UNWRITTEN: void TIF_Render_Implement::SetLocalFeedbackParams(float, float, float, float, float, float, float, float) { }




// UNWRITTEN: void TIF_Render_Implement::SetObjectGlowEnable(bool isEnabled)
// {

// }

// UNWRITTEN: void TIF_Render_Implement::SetObjectGlowParams(float red, float green, float blue)
// {

// }




// UNWRITTEN: void TIF_Render_Implement::SetCCTVEnable(bool isEnabled)
// {

// }

// UNWRITTEN: void TIF_Render_Implement::SetCCTVParams(float noiseScale, float barScale, float barSpeed)
// {

// }

// UNWRITTEN: void TIF_Render_Implement::SetCCTVTextures(void* pNoiseTexture, void* pBarsTexture)
// {

// }




// UNWRITTEN: void TIF_Render_Implement::PauseFXCaptureScreen()
// {

// }

// UNWRITTEN: void TIF_Render_Implement::PauseFXReleaseScreen()
// {

// }

// UNWRITTEN: void TIF_Render_Implement::PauseFXBlendScreen(float blendVal)
// {

// }




// UNWRITTEN: void TIF_Render_Implement::SetStillBlurEnable(bool isEnabled)
// {

// }

// UNWRITTEN: void TIF_Render_Implement::SetStillBlurParams(float xZoom, float yZoom)
// {

// }

// UNWRITTEN: void TIF_Render_Implement::SetStillBlurTexture(void* pBlurTexture)
// {

// }




// UNWRITTEN: void TIF_Render_Implement::SetRainSheetEnable(bool isEnabled)
// {

// }




// UNWRITTEN: void TIF_Render_Implement::SetRainSheetView(bool bFromIndoors) { }

// UNWRITTEN: void TIF_Render_Implement::SetRainSheetParams(const TVector&, float density, float)
// {

// }



// UNWRITTEN: void TIF_Render_Implement::SetRainSheetTexture(void*) { }




// UNWRITTEN: void TIF_Render_Implement::SetBlurEnable(bool isEnabled)
// {

// }

// UNWRITTEN: void TIF_Render_Implement::SetBlurParams(float red, float green, float blue, float blendAmount)
// {

// }




// UNWRITTEN: void TIF_Render_Implement::SetDesaturateEnable(bool isEnabled)
// {

// }

// UNWRITTEN: void TIF_Render_Implement::SetDesaturateParams(unsigned int cutOffType, float hiCutOff, const TRGBA& hiTint, float loCutOff, const TRGBA& loTint)
// {

// }




// UNWRITTEN: void TIF_Render_Implement::SetGloomEnable(bool isEnabled)
// {

// }

// UNWRITTEN: void TIF_Render_Implement::SetGloomParams(float fadeNear, float fadeFar, float red, float green, float blue, float density)
// {

// }
