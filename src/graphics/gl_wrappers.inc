#define GL_FUNCTION_COUNT 1264
static void *g_gl_functions[GL_FUNCTION_COUNT];
static const char *const g_gl_names[GL_FUNCTION_COUNT] = {
"glAccum",
"glActiveShaderProgram",
"glActiveStencilFaceEXT",
"glActiveTexture",
"glActiveTextureARB",
"glAlphaFunc",
"glAreTexturesResident",
"glArrayElement",
"glAttachObjectARB",
"glAttachShader",
"glBegin",
"glBeginConditionalRender",
"glBeginConditionalRenderNV",
"glBeginQuery",
"glBeginQueryARB",
"glBeginQueryIndexed",
"glBeginTransformFeedback",
"glBeginTransformFeedbackEXT",
"glBindAttribLocation",
"glBindAttribLocationARB",
"glBindBuffer",
"glBindBufferARB",
"glBindBufferBase",
"glBindBufferBaseEXT",
"glBindBufferOffsetEXT",
"glBindBufferRange",
"glBindBufferRangeEXT",
"glBindFragDataLocation",
"glBindFragDataLocationEXT",
"glBindFragDataLocationIndexed",
"glBindFramebuffer",
"glBindFramebufferEXT",
"glBindProgramARB",
"glBindProgramPipeline",
"glBindRenderbuffer",
"glBindRenderbufferEXT",
"glBindSampler",
"glBindTexture",
"glBindTransformFeedback",
"glBindVertexArray",
"glBindVertexArrayAPPLE",
"glBitmap",
"glBlendColor",
"glBlendColorEXT",
"glBlendEquation",
"glBlendEquationEXT",
"glBlendEquationSeparate",
"glBlendEquationSeparateATI",
"glBlendEquationSeparateEXT",
"glBlendEquationSeparatei",
"glBlendEquationSeparateiARB",
"glBlendEquationi",
"glBlendEquationiARB",
"glBlendFunc",
"glBlendFuncSeparate",
"glBlendFuncSeparateEXT",
"glBlendFuncSeparatei",
"glBlendFuncSeparateiARB",
"glBlendFunci",
"glBlendFunciARB",
"glBlitFramebuffer",
"glBlitFramebufferEXT",
"glBufferData",
"glBufferDataARB",
"glBufferParameteriAPPLE",
"glBufferSubData",
"glBufferSubDataARB",
"glCallList",
"glCallLists",
"glCheckFramebufferStatus",
"glCheckFramebufferStatusEXT",
"glClampColor",
"glClampColorARB",
"glClear",
"glClearAccum",
"glClearBufferfi",
"glClearBufferfv",
"glClearBufferiv",
"glClearBufferuiv",
"glClearColor",
"glClearColorIiEXT",
"glClearColorIuiEXT",
"glClearDepth",
"glClearDepthf",
"glClearIndex",
"glClearStencil",
"glClientActiveTexture",
"glClientActiveTextureARB",
"glClientWaitSync",
"glClipPlane",
"glColor3b",
"glColor3bv",
"glColor3d",
"glColor3dv",
"glColor3f",
"glColor3fv",
"glColor3i",
"glColor3iv",
"glColor3s",
"glColor3sv",
"glColor3ub",
"glColor3ubv",
"glColor3ui",
"glColor3uiv",
"glColor3us",
"glColor3usv",
"glColor4b",
"glColor4bv",
"glColor4d",
"glColor4dv",
"glColor4f",
"glColor4fv",
"glColor4i",
"glColor4iv",
"glColor4s",
"glColor4sv",
"glColor4ub",
"glColor4ubv",
"glColor4ui",
"glColor4uiv",
"glColor4us",
"glColor4usv",
"glColorMask",
"glColorMaskIndexedEXT",
"glColorMaski",
"glColorMaterial",
"glColorPointer",
"glColorSubTable",
"glColorSubTableEXT",
"glColorTable",
"glColorTableEXT",
"glColorTableParameterfv",
"glColorTableParameteriv",
"glCombinerInputNV",
"glCombinerOutputNV",
"glCombinerParameterfNV",
"glCombinerParameterfvNV",
"glCombinerParameteriNV",
"glCombinerParameterivNV",
"glCombinerStageParameterfvNV",
"glCompileShader",
"glCompileShaderARB",
"glCompileShaderIncludeARB",
"glCompressedTexImage1D",
"glCompressedTexImage1DARB",
"glCompressedTexImage2D",
"glCompressedTexImage2DARB",
"glCompressedTexImage3D",
"glCompressedTexImage3DARB",
"glCompressedTexSubImage1D",
"glCompressedTexSubImage1DARB",
"glCompressedTexSubImage2D",
"glCompressedTexSubImage2DARB",
"glCompressedTexSubImage3D",
"glCompressedTexSubImage3DARB",
"glConvolutionFilter1D",
"glConvolutionFilter2D",
"glConvolutionParameterf",
"glConvolutionParameterfv",
"glConvolutionParameteri",
"glConvolutionParameteriv",
"glCopyBufferSubData",
"glCopyColorSubTable",
"glCopyColorTable",
"glCopyConvolutionFilter1D",
"glCopyConvolutionFilter2D",
"glCopyPixels",
"glCopyTexImage1D",
"glCopyTexImage2D",
"glCopyTexSubImage1D",
"glCopyTexSubImage2D",
"glCopyTexSubImage3D",
"glCreateProgram",
"glCreateProgramObjectARB",
"glCreateShader",
"glCreateShaderObjectARB",
"glCreateShaderProgramv",
"glCullFace",
"glDeleteBuffers",
"glDeleteBuffersARB",
"glDeleteFencesAPPLE",
"glDeleteFramebuffers",
"glDeleteFramebuffersEXT",
"glDeleteLists",
"glDeleteNamedStringARB",
"glDeleteObjectARB",
"glDeleteProgram",
"glDeleteProgramPipelines",
"glDeleteProgramsARB",
"glDeleteQueries",
"glDeleteQueriesARB",
"glDeleteRenderbuffers",
"glDeleteRenderbuffersEXT",
"glDeleteSamplers",
"glDeleteShader",
"glDeleteSync",
"glDeleteTextures",
"glDeleteTransformFeedbacks",
"glDeleteVertexArrays",
"glDeleteVertexArraysAPPLE",
"glDepthBoundsEXT",
"glDepthFunc",
"glDepthMask",
"glDepthRange",
"glDepthRangeArrayv",
"glDepthRangeIndexed",
"glDepthRangef",
"glDetachObjectARB",
"glDetachShader",
"glDisable",
"glDisableClientState",
"glDisableIndexedEXT",
"glDisableVertexAttribAPPLE",
"glDisableVertexAttribArray",
"glDisableVertexAttribArrayARB",
"glDisablei",
"glDrawArrays",
"glDrawArraysIndirect",
"glDrawArraysInstanced",
"glDrawArraysInstancedARB",
"glDrawBuffer",
"glDrawBuffers",
"glDrawBuffersARB",
"glDrawElementArrayAPPLE",
"glDrawElements",
"glDrawElementsBaseVertex",
"glDrawElementsIndirect",
"glDrawElementsInstanced",
"glDrawElementsInstancedARB",
"glDrawElementsInstancedBaseVertex",
"glDrawPixels",
"glDrawRangeElementArrayAPPLE",
"glDrawRangeElements",
"glDrawRangeElementsBaseVertex",
"glDrawRangeElementsEXT",
"glDrawTransformFeedback",
"glDrawTransformFeedbackStream",
"glEdgeFlag",
"glEdgeFlagPointer",
"glEdgeFlagv",
"glElementPointerAPPLE",
"glEnable",
"glEnableClientState",
"glEnableIndexedEXT",
"glEnableVertexAttribAPPLE",
"glEnableVertexAttribArray",
"glEnableVertexAttribArrayARB",
"glEnablei",
"glEnd",
"glEndConditionalRender",
"glEndConditionalRenderNV",
"glEndList",
"glEndQuery",
"glEndQueryARB",
"glEndQueryIndexed",
"glEndTransformFeedback",
"glEndTransformFeedbackEXT",
"glEvalCoord1d",
"glEvalCoord1dv",
"glEvalCoord1f",
"glEvalCoord1fv",
"glEvalCoord2d",
"glEvalCoord2dv",
"glEvalCoord2f",
"glEvalCoord2fv",
"glEvalMesh1",
"glEvalMesh2",
"glEvalPoint1",
"glEvalPoint2",
"glFeedbackBuffer",
"glFenceSync",
"glFinalCombinerInputNV",
"glFinish",
"glFinishFenceAPPLE",
"glFinishObjectAPPLE",
"glFlush",
"glFlushMappedBufferRange",
"glFlushMappedBufferRangeAPPLE",
"glFlushVertexArrayRangeAPPLE",
"glFogCoordPointer",
"glFogCoordPointerEXT",
"glFogCoordd",
"glFogCoorddEXT",
"glFogCoorddv",
"glFogCoorddvEXT",
"glFogCoordf",
"glFogCoordfEXT",
"glFogCoordfv",
"glFogCoordfvEXT",
"glFogf",
"glFogfv",
"glFogi",
"glFogiv",
"glFramebufferRenderbuffer",
"glFramebufferRenderbufferEXT",
"glFramebufferTexture",
"glFramebufferTexture1D",
"glFramebufferTexture1DEXT",
"glFramebufferTexture2D",
"glFramebufferTexture2DEXT",
"glFramebufferTexture3D",
"glFramebufferTexture3DEXT",
"glFramebufferTextureEXT",
"glFramebufferTextureFaceEXT",
"glFramebufferTextureLayer",
"glFramebufferTextureLayerEXT",
"glFrontFace",
"glFrustum",
"glGenBuffers",
"glGenBuffersARB",
"glGenFencesAPPLE",
"glGenFramebuffers",
"glGenFramebuffersEXT",
"glGenLists",
"glGenProgramPipelines",
"glGenProgramsARB",
"glGenQueries",
"glGenQueriesARB",
"glGenRenderbuffers",
"glGenRenderbuffersEXT",
"glGenSamplers",
"glGenTextures",
"glGenTransformFeedbacks",
"glGenVertexArrays",
"glGenVertexArraysAPPLE",
"glGenerateMipmap",
"glGenerateMipmapEXT",
"glGetActiveAttrib",
"glGetActiveAttribARB",
"glGetActiveSubroutineName",
"glGetActiveSubroutineUniformName",
"glGetActiveSubroutineUniformiv",
"glGetActiveUniform",
"glGetActiveUniformARB",
"glGetActiveUniformBlockName",
"glGetActiveUniformBlockiv",
"glGetActiveUniformName",
"glGetActiveUniformsiv",
"glGetAttachedObjectsARB",
"glGetAttachedShaders",
"glGetAttribLocation",
"glGetAttribLocationARB",
"glGetBooleanIndexedvEXT",
"glGetBooleani_v",
"glGetBooleanv",
"glGetBufferParameteri64v",
"glGetBufferParameteriv",
"glGetBufferParameterivARB",
"glGetBufferPointerv",
"glGetBufferPointervARB",
"glGetBufferSubData",
"glGetBufferSubDataARB",
"glGetClipPlane",
"glGetColorTable",
"glGetColorTableEXT",
"glGetColorTableParameterfv",
"glGetColorTableParameterfvEXT",
"glGetColorTableParameteriv",
"glGetColorTableParameterivEXT",
"glGetCombinerInputParameterfvNV",
"glGetCombinerInputParameterivNV",
"glGetCombinerOutputParameterfvNV",
"glGetCombinerOutputParameterivNV",
"glGetCombinerStageParameterfvNV",
"glGetCompressedTexImage",
"glGetCompressedTexImageARB",
"glGetConvolutionFilter",
"glGetConvolutionParameterfv",
"glGetConvolutionParameteriv",
"glGetDoublei_v",
"glGetDoublev",
"glGetError",
"glGetFinalCombinerInputParameterfvNV",
"glGetFinalCombinerInputParameterivNV",
"glGetFloati_v",
"glGetFloatv",
"glGetFragDataIndex",
"glGetFragDataLocation",
"glGetFragDataLocationEXT",
"glGetFramebufferAttachmentParameteriv",
"glGetFramebufferAttachmentParameterivEXT",
"glGetHandleARB",
"glGetHistogram",
"glGetHistogramParameterfv",
"glGetHistogramParameteriv",
"glGetInfoLogARB",
"glGetInteger64i_v",
"glGetInteger64v",
"glGetIntegerIndexedvEXT",
"glGetIntegeri_v",
"glGetIntegerv",
"glGetInternalformativ",
"glGetLightfv",
"glGetLightiv",
"glGetMapdv",
"glGetMapfv",
"glGetMapiv",
"glGetMaterialfv",
"glGetMaterialiv",
"glGetMinmax",
"glGetMinmaxParameterfv",
"glGetMinmaxParameteriv",
"glGetMultisamplefv",
"glGetNamedStringARB",
"glGetNamedStringivARB",
"glGetObjectLabelEXT",
"glGetObjectParameterfvARB",
"glGetObjectParameterivAPPLE",
"glGetObjectParameterivARB",
"glGetPixelMapfv",
"glGetPixelMapuiv",
"glGetPixelMapusv",
"glGetPointerv",
"glGetPolygonStipple",
"glGetProgramBinary",
"glGetProgramEnvParameterdvARB",
"glGetProgramEnvParameterfvARB",
"glGetProgramInfoLog",
"glGetProgramLocalParameterdvARB",
"glGetProgramLocalParameterfvARB",
"glGetProgramPipelineInfoLog",
"glGetProgramPipelineiv",
"glGetProgramStageiv",
"glGetProgramStringARB",
"glGetProgramiv",
"glGetProgramivARB",
"glGetQueryIndexediv",
"glGetQueryObjecti64v",
"glGetQueryObjecti64vEXT",
"glGetQueryObjectiv",
"glGetQueryObjectivARB",
"glGetQueryObjectui64v",
"glGetQueryObjectui64vEXT",
"glGetQueryObjectuiv",
"glGetQueryObjectuivARB",
"glGetQueryiv",
"glGetQueryivARB",
"glGetRenderbufferParameteriv",
"glGetRenderbufferParameterivEXT",
"glGetSamplerParameterIiv",
"glGetSamplerParameterIuiv",
"glGetSamplerParameterfv",
"glGetSamplerParameteriv",
"glGetSeparableFilter",
"glGetShaderInfoLog",
"glGetShaderPrecisionFormat",
"glGetShaderSource",
"glGetShaderSourceARB",
"glGetShaderiv",
"glGetString",
"glGetStringi",
"glGetSubroutineIndex",
"glGetSubroutineUniformLocation",
"glGetSynciv",
"glGetTexEnvfv",
"glGetTexEnviv",
"glGetTexGendv",
"glGetTexGenfv",
"glGetTexGeniv",
"glGetTexImage",
"glGetTexLevelParameterfv",
"glGetTexLevelParameteriv",
"glGetTexParameterIiv",
"glGetTexParameterIivEXT",
"glGetTexParameterIuiv",
"glGetTexParameterIuivEXT",
"glGetTexParameterPointervAPPLE",
"glGetTexParameterfv",
"glGetTexParameteriv",
"glGetTransformFeedbackVarying",
"glGetTransformFeedbackVaryingEXT",
"glGetUniformBlockIndex",
"glGetUniformBufferSizeEXT",
"glGetUniformIndices",
"glGetUniformLocation",
"glGetUniformLocationARB",
"glGetUniformOffsetEXT",
"glGetUniformSubroutineuiv",
"glGetUniformdv",
"glGetUniformfv",
"glGetUniformfvARB",
"glGetUniformiv",
"glGetUniformivARB",
"glGetUniformuiv",
"glGetUniformuivEXT",
"glGetVertexAttribIiv",
"glGetVertexAttribIivEXT",
"glGetVertexAttribIuiv",
"glGetVertexAttribIuivEXT",
"glGetVertexAttribLdv",
"glGetVertexAttribPointerv",
"glGetVertexAttribPointervARB",
"glGetVertexAttribdv",
"glGetVertexAttribdvARB",
"glGetVertexAttribfv",
"glGetVertexAttribfvARB",
"glGetVertexAttribiv",
"glGetVertexAttribivARB",
"glHint",
"glHistogram",
"glIndexMask",
"glIndexPointer",
"glIndexd",
"glIndexdv",
"glIndexf",
"glIndexfv",
"glIndexi",
"glIndexiv",
"glIndexs",
"glIndexsv",
"glIndexub",
"glIndexubv",
"glInitNames",
"glInsertEventMarkerEXT",
"glInterleavedArrays",
"glIsBuffer",
"glIsBufferARB",
"glIsEnabled",
"glIsEnabledIndexedEXT",
"glIsEnabledi",
"glIsFenceAPPLE",
"glIsFramebuffer",
"glIsFramebufferEXT",
"glIsList",
"glIsNamedStringARB",
"glIsProgram",
"glIsProgramARB",
"glIsProgramPipeline",
"glIsQuery",
"glIsQueryARB",
"glIsRenderbuffer",
"glIsRenderbufferEXT",
"glIsSampler",
"glIsShader",
"glIsSync",
"glIsTexture",
"glIsTransformFeedback",
"glIsVertexArray",
"glIsVertexArrayAPPLE",
"glIsVertexAttribEnabledAPPLE",
"glLabelObjectEXT",
"glLightModelf",
"glLightModelfv",
"glLightModeli",
"glLightModeliv",
"glLightf",
"glLightfv",
"glLighti",
"glLightiv",
"glLineStipple",
"glLineWidth",
"glLinkProgram",
"glLinkProgramARB",
"glListBase",
"glLoadIdentity",
"glLoadMatrixd",
"glLoadMatrixf",
"glLoadName",
"glLoadTransposeMatrixd",
"glLoadTransposeMatrixdARB",
"glLoadTransposeMatrixf",
"glLoadTransposeMatrixfARB",
"glLockArraysEXT",
"glLogicOp",
"glMap1d",
"glMap1f",
"glMap2d",
"glMap2f",
"glMapBuffer",
"glMapBufferARB",
"glMapBufferRange",
"glMapGrid1d",
"glMapGrid1f",
"glMapGrid2d",
"glMapGrid2f",
"glMapVertexAttrib1dAPPLE",
"glMapVertexAttrib1fAPPLE",
"glMapVertexAttrib2dAPPLE",
"glMapVertexAttrib2fAPPLE",
"glMaterialf",
"glMaterialfv",
"glMateriali",
"glMaterialiv",
"glMatrixMode",
"glMinSampleShading",
"glMinSampleShadingARB",
"glMinmax",
"glMultMatrixd",
"glMultMatrixf",
"glMultTransposeMatrixd",
"glMultTransposeMatrixdARB",
"glMultTransposeMatrixf",
"glMultTransposeMatrixfARB",
"glMultiDrawArrays",
"glMultiDrawArraysEXT",
"glMultiDrawElementArrayAPPLE",
"glMultiDrawElements",
"glMultiDrawElementsBaseVertex",
"glMultiDrawElementsEXT",
"glMultiDrawElementsIndirectAPPLE",
"glMultiDrawRangeElementArrayAPPLE",
"glMultiTexCoord1d",
"glMultiTexCoord1dARB",
"glMultiTexCoord1dv",
"glMultiTexCoord1dvARB",
"glMultiTexCoord1f",
"glMultiTexCoord1fARB",
"glMultiTexCoord1fv",
"glMultiTexCoord1fvARB",
"glMultiTexCoord1i",
"glMultiTexCoord1iARB",
"glMultiTexCoord1iv",
"glMultiTexCoord1ivARB",
"glMultiTexCoord1s",
"glMultiTexCoord1sARB",
"glMultiTexCoord1sv",
"glMultiTexCoord1svARB",
"glMultiTexCoord2d",
"glMultiTexCoord2dARB",
"glMultiTexCoord2dv",
"glMultiTexCoord2dvARB",
"glMultiTexCoord2f",
"glMultiTexCoord2fARB",
"glMultiTexCoord2fv",
"glMultiTexCoord2fvARB",
"glMultiTexCoord2i",
"glMultiTexCoord2iARB",
"glMultiTexCoord2iv",
"glMultiTexCoord2ivARB",
"glMultiTexCoord2s",
"glMultiTexCoord2sARB",
"glMultiTexCoord2sv",
"glMultiTexCoord2svARB",
"glMultiTexCoord3d",
"glMultiTexCoord3dARB",
"glMultiTexCoord3dv",
"glMultiTexCoord3dvARB",
"glMultiTexCoord3f",
"glMultiTexCoord3fARB",
"glMultiTexCoord3fv",
"glMultiTexCoord3fvARB",
"glMultiTexCoord3i",
"glMultiTexCoord3iARB",
"glMultiTexCoord3iv",
"glMultiTexCoord3ivARB",
"glMultiTexCoord3s",
"glMultiTexCoord3sARB",
"glMultiTexCoord3sv",
"glMultiTexCoord3svARB",
"glMultiTexCoord4d",
"glMultiTexCoord4dARB",
"glMultiTexCoord4dv",
"glMultiTexCoord4dvARB",
"glMultiTexCoord4f",
"glMultiTexCoord4fARB",
"glMultiTexCoord4fv",
"glMultiTexCoord4fvARB",
"glMultiTexCoord4i",
"glMultiTexCoord4iARB",
"glMultiTexCoord4iv",
"glMultiTexCoord4ivARB",
"glMultiTexCoord4s",
"glMultiTexCoord4sARB",
"glMultiTexCoord4sv",
"glMultiTexCoord4svARB",
"glNamedStringARB",
"glNewList",
"glNormal3b",
"glNormal3bv",
"glNormal3d",
"glNormal3dv",
"glNormal3f",
"glNormal3fv",
"glNormal3i",
"glNormal3iv",
"glNormal3s",
"glNormal3sv",
"glNormalPointer",
"glObjectPurgeableAPPLE",
"glObjectUnpurgeableAPPLE",
"glOrtho",
"glPNTrianglesfATI",
"glPNTrianglesiATI",
"glPassThrough",
"glPatchParameterfv",
"glPatchParameteri",
"glPauseTransformFeedback",
"glPixelMapfv",
"glPixelMapuiv",
"glPixelMapusv",
"glPixelStoref",
"glPixelStorei",
"glPixelTransferf",
"glPixelTransferi",
"glPixelZoom",
"glPointParameterf",
"glPointParameterfARB",
"glPointParameterfv",
"glPointParameterfvARB",
"glPointParameteri",
"glPointParameteriNV",
"glPointParameteriv",
"glPointParameterivNV",
"glPointSize",
"glPolygonMode",
"glPolygonOffset",
"glPolygonStipple",
"glPopAttrib",
"glPopClientAttrib",
"glPopGroupMarkerEXT",
"glPopMatrix",
"glPopName",
"glPrimitiveRestartIndex",
"glPrioritizeTextures",
"glProgramBinary",
"glProgramEnvParameter4dARB",
"glProgramEnvParameter4dvARB",
"glProgramEnvParameter4fARB",
"glProgramEnvParameter4fvARB",
"glProgramEnvParameters4fvEXT",
"glProgramLocalParameter4dARB",
"glProgramLocalParameter4dvARB",
"glProgramLocalParameter4fARB",
"glProgramLocalParameter4fvARB",
"glProgramLocalParameters4fvEXT",
"glProgramParameteri",
"glProgramParameteriEXT",
"glProgramStringARB",
"glProgramUniform1d",
"glProgramUniform1dv",
"glProgramUniform1f",
"glProgramUniform1fv",
"glProgramUniform1i",
"glProgramUniform1iv",
"glProgramUniform1ui",
"glProgramUniform1uiv",
"glProgramUniform2d",
"glProgramUniform2dv",
"glProgramUniform2f",
"glProgramUniform2fv",
"glProgramUniform2i",
"glProgramUniform2iv",
"glProgramUniform2ui",
"glProgramUniform2uiv",
"glProgramUniform3d",
"glProgramUniform3dv",
"glProgramUniform3f",
"glProgramUniform3fv",
"glProgramUniform3i",
"glProgramUniform3iv",
"glProgramUniform3ui",
"glProgramUniform3uiv",
"glProgramUniform4d",
"glProgramUniform4dv",
"glProgramUniform4f",
"glProgramUniform4fv",
"glProgramUniform4i",
"glProgramUniform4iv",
"glProgramUniform4ui",
"glProgramUniform4uiv",
"glProgramUniformMatrix2dv",
"glProgramUniformMatrix2fv",
"glProgramUniformMatrix2x3dv",
"glProgramUniformMatrix2x3fv",
"glProgramUniformMatrix2x4dv",
"glProgramUniformMatrix2x4fv",
"glProgramUniformMatrix3dv",
"glProgramUniformMatrix3fv",
"glProgramUniformMatrix3x2dv",
"glProgramUniformMatrix3x2fv",
"glProgramUniformMatrix3x4dv",
"glProgramUniformMatrix3x4fv",
"glProgramUniformMatrix4dv",
"glProgramUniformMatrix4fv",
"glProgramUniformMatrix4x2dv",
"glProgramUniformMatrix4x2fv",
"glProgramUniformMatrix4x3dv",
"glProgramUniformMatrix4x3fv",
"glProvokingVertex",
"glProvokingVertexEXT",
"glPushAttrib",
"glPushClientAttrib",
"glPushGroupMarkerEXT",
"glPushMatrix",
"glPushName",
"glQueryCounter",
"glRasterPos2d",
"glRasterPos2dv",
"glRasterPos2f",
"glRasterPos2fv",
"glRasterPos2i",
"glRasterPos2iv",
"glRasterPos2s",
"glRasterPos2sv",
"glRasterPos3d",
"glRasterPos3dv",
"glRasterPos3f",
"glRasterPos3fv",
"glRasterPos3i",
"glRasterPos3iv",
"glRasterPos3s",
"glRasterPos3sv",
"glRasterPos4d",
"glRasterPos4dv",
"glRasterPos4f",
"glRasterPos4fv",
"glRasterPos4i",
"glRasterPos4iv",
"glRasterPos4s",
"glRasterPos4sv",
"glReadBuffer",
"glReadPixels",
"glRectd",
"glRectdv",
"glRectf",
"glRectfv",
"glRecti",
"glRectiv",
"glRects",
"glRectsv",
"glReleaseShaderCompiler",
"glRenderMode",
"glRenderbufferStorage",
"glRenderbufferStorageEXT",
"glRenderbufferStorageMultisample",
"glRenderbufferStorageMultisampleEXT",
"glResetHistogram",
"glResetMinmax",
"glResumeTransformFeedback",
"glRotated",
"glRotatef",
"glSampleCoverage",
"glSampleCoverageARB",
"glSampleMaski",
"glSamplerParameterIiv",
"glSamplerParameterIuiv",
"glSamplerParameterf",
"glSamplerParameterfv",
"glSamplerParameteri",
"glSamplerParameteriv",
"glScaled",
"glScalef",
"glScissor",
"glScissorArrayv",
"glScissorIndexed",
"glScissorIndexedv",
"glSecondaryColor3b",
"glSecondaryColor3bEXT",
"glSecondaryColor3bv",
"glSecondaryColor3bvEXT",
"glSecondaryColor3d",
"glSecondaryColor3dEXT",
"glSecondaryColor3dv",
"glSecondaryColor3dvEXT",
"glSecondaryColor3f",
"glSecondaryColor3fEXT",
"glSecondaryColor3fv",
"glSecondaryColor3fvEXT",
"glSecondaryColor3i",
"glSecondaryColor3iEXT",
"glSecondaryColor3iv",
"glSecondaryColor3ivEXT",
"glSecondaryColor3s",
"glSecondaryColor3sEXT",
"glSecondaryColor3sv",
"glSecondaryColor3svEXT",
"glSecondaryColor3ub",
"glSecondaryColor3ubEXT",
"glSecondaryColor3ubv",
"glSecondaryColor3ubvEXT",
"glSecondaryColor3ui",
"glSecondaryColor3uiEXT",
"glSecondaryColor3uiv",
"glSecondaryColor3uivEXT",
"glSecondaryColor3us",
"glSecondaryColor3usEXT",
"glSecondaryColor3usv",
"glSecondaryColor3usvEXT",
"glSecondaryColorPointer",
"glSecondaryColorPointerEXT",
"glSelectBuffer",
"glSeparableFilter2D",
"glSetFenceAPPLE",
"glShadeModel",
"glShaderBinary",
"glShaderSource",
"glShaderSourceARB",
"glStencilFunc",
"glStencilFuncSeparate",
"glStencilFuncSeparateATI",
"glStencilMask",
"glStencilMaskSeparate",
"glStencilOp",
"glStencilOpSeparate",
"glStencilOpSeparateATI",
"glTestFenceAPPLE",
"glTestObjectAPPLE",
"glTexBuffer",
"glTexCoord1d",
"glTexCoord1dv",
"glTexCoord1f",
"glTexCoord1fv",
"glTexCoord1i",
"glTexCoord1iv",
"glTexCoord1s",
"glTexCoord1sv",
"glTexCoord2d",
"glTexCoord2dv",
"glTexCoord2f",
"glTexCoord2fv",
"glTexCoord2i",
"glTexCoord2iv",
"glTexCoord2s",
"glTexCoord2sv",
"glTexCoord3d",
"glTexCoord3dv",
"glTexCoord3f",
"glTexCoord3fv",
"glTexCoord3i",
"glTexCoord3iv",
"glTexCoord3s",
"glTexCoord3sv",
"glTexCoord4d",
"glTexCoord4dv",
"glTexCoord4f",
"glTexCoord4fv",
"glTexCoord4i",
"glTexCoord4iv",
"glTexCoord4s",
"glTexCoord4sv",
"glTexCoordPointer",
"glTexEnvf",
"glTexEnvfv",
"glTexEnvi",
"glTexEnviv",
"glTexGend",
"glTexGendv",
"glTexGenf",
"glTexGenfv",
"glTexGeni",
"glTexGeniv",
"glTexImage1D",
"glTexImage2D",
"glTexImage2DMultisample",
"glTexImage3D",
"glTexImage3DMultisample",
"glTexParameterIiv",
"glTexParameterIivEXT",
"glTexParameterIuiv",
"glTexParameterIuivEXT",
"glTexParameterf",
"glTexParameterfv",
"glTexParameteri",
"glTexParameteriv",
"glTexStorage1D",
"glTexStorage2D",
"glTexStorage3D",
"glTexSubImage1D",
"glTexSubImage2D",
"glTexSubImage3D",
"glTextureBarrierNV",
"glTextureRangeAPPLE",
"glTransformFeedbackVaryings",
"glTransformFeedbackVaryingsEXT",
"glTranslated",
"glTranslatef",
"glUniform1d",
"glUniform1dv",
"glUniform1f",
"glUniform1fARB",
"glUniform1fv",
"glUniform1fvARB",
"glUniform1i",
"glUniform1iARB",
"glUniform1iv",
"glUniform1ivARB",
"glUniform1ui",
"glUniform1uiEXT",
"glUniform1uiv",
"glUniform1uivEXT",
"glUniform2d",
"glUniform2dv",
"glUniform2f",
"glUniform2fARB",
"glUniform2fv",
"glUniform2fvARB",
"glUniform2i",
"glUniform2iARB",
"glUniform2iv",
"glUniform2ivARB",
"glUniform2ui",
"glUniform2uiEXT",
"glUniform2uiv",
"glUniform2uivEXT",
"glUniform3d",
"glUniform3dv",
"glUniform3f",
"glUniform3fARB",
"glUniform3fv",
"glUniform3fvARB",
"glUniform3i",
"glUniform3iARB",
"glUniform3iv",
"glUniform3ivARB",
"glUniform3ui",
"glUniform3uiEXT",
"glUniform3uiv",
"glUniform3uivEXT",
"glUniform4d",
"glUniform4dv",
"glUniform4f",
"glUniform4fARB",
"glUniform4fv",
"glUniform4fvARB",
"glUniform4i",
"glUniform4iARB",
"glUniform4iv",
"glUniform4ivARB",
"glUniform4ui",
"glUniform4uiEXT",
"glUniform4uiv",
"glUniform4uivEXT",
"glUniformBlockBinding",
"glUniformBufferEXT",
"glUniformMatrix2dv",
"glUniformMatrix2fv",
"glUniformMatrix2fvARB",
"glUniformMatrix2x3dv",
"glUniformMatrix2x3fv",
"glUniformMatrix2x4dv",
"glUniformMatrix2x4fv",
"glUniformMatrix3dv",
"glUniformMatrix3fv",
"glUniformMatrix3fvARB",
"glUniformMatrix3x2dv",
"glUniformMatrix3x2fv",
"glUniformMatrix3x4dv",
"glUniformMatrix3x4fv",
"glUniformMatrix4dv",
"glUniformMatrix4fv",
"glUniformMatrix4fvARB",
"glUniformMatrix4x2dv",
"glUniformMatrix4x2fv",
"glUniformMatrix4x3dv",
"glUniformMatrix4x3fv",
"glUniformSubroutinesuiv",
"glUnlockArraysEXT",
"glUnmapBuffer",
"glUnmapBufferARB",
"glUseProgram",
"glUseProgramObjectARB",
"glUseProgramStages",
"glValidateProgram",
"glValidateProgramARB",
"glValidateProgramPipeline",
"glVertex2d",
"glVertex2dv",
"glVertex2f",
"glVertex2fv",
"glVertex2i",
"glVertex2iv",
"glVertex2s",
"glVertex2sv",
"glVertex3d",
"glVertex3dv",
"glVertex3f",
"glVertex3fv",
"glVertex3i",
"glVertex3iv",
"glVertex3s",
"glVertex3sv",
"glVertex4d",
"glVertex4dv",
"glVertex4f",
"glVertex4fv",
"glVertex4i",
"glVertex4iv",
"glVertex4s",
"glVertex4sv",
"glVertexArrayParameteriAPPLE",
"glVertexArrayRangeAPPLE",
"glVertexAttrib1d",
"glVertexAttrib1dARB",
"glVertexAttrib1dv",
"glVertexAttrib1dvARB",
"glVertexAttrib1f",
"glVertexAttrib1fARB",
"glVertexAttrib1fv",
"glVertexAttrib1fvARB",
"glVertexAttrib1s",
"glVertexAttrib1sARB",
"glVertexAttrib1sv",
"glVertexAttrib1svARB",
"glVertexAttrib2d",
"glVertexAttrib2dARB",
"glVertexAttrib2dv",
"glVertexAttrib2dvARB",
"glVertexAttrib2f",
"glVertexAttrib2fARB",
"glVertexAttrib2fv",
"glVertexAttrib2fvARB",
"glVertexAttrib2s",
"glVertexAttrib2sARB",
"glVertexAttrib2sv",
"glVertexAttrib2svARB",
"glVertexAttrib3d",
"glVertexAttrib3dARB",
"glVertexAttrib3dv",
"glVertexAttrib3dvARB",
"glVertexAttrib3f",
"glVertexAttrib3fARB",
"glVertexAttrib3fv",
"glVertexAttrib3fvARB",
"glVertexAttrib3s",
"glVertexAttrib3sARB",
"glVertexAttrib3sv",
"glVertexAttrib3svARB",
"glVertexAttrib4Nbv",
"glVertexAttrib4NbvARB",
"glVertexAttrib4Niv",
"glVertexAttrib4NivARB",
"glVertexAttrib4Nsv",
"glVertexAttrib4NsvARB",
"glVertexAttrib4Nub",
"glVertexAttrib4NubARB",
"glVertexAttrib4Nubv",
"glVertexAttrib4NubvARB",
"glVertexAttrib4Nuiv",
"glVertexAttrib4NuivARB",
"glVertexAttrib4Nusv",
"glVertexAttrib4NusvARB",
"glVertexAttrib4bv",
"glVertexAttrib4bvARB",
"glVertexAttrib4d",
"glVertexAttrib4dARB",
"glVertexAttrib4dv",
"glVertexAttrib4dvARB",
"glVertexAttrib4f",
"glVertexAttrib4fARB",
"glVertexAttrib4fv",
"glVertexAttrib4fvARB",
"glVertexAttrib4iv",
"glVertexAttrib4ivARB",
"glVertexAttrib4s",
"glVertexAttrib4sARB",
"glVertexAttrib4sv",
"glVertexAttrib4svARB",
"glVertexAttrib4ubv",
"glVertexAttrib4ubvARB",
"glVertexAttrib4uiv",
"glVertexAttrib4uivARB",
"glVertexAttrib4usv",
"glVertexAttrib4usvARB",
"glVertexAttribDivisor",
"glVertexAttribDivisorARB",
"glVertexAttribI1i",
"glVertexAttribI1iEXT",
"glVertexAttribI1iv",
"glVertexAttribI1ivEXT",
"glVertexAttribI1ui",
"glVertexAttribI1uiEXT",
"glVertexAttribI1uiv",
"glVertexAttribI1uivEXT",
"glVertexAttribI2i",
"glVertexAttribI2iEXT",
"glVertexAttribI2iv",
"glVertexAttribI2ivEXT",
"glVertexAttribI2ui",
"glVertexAttribI2uiEXT",
"glVertexAttribI2uiv",
"glVertexAttribI2uivEXT",
"glVertexAttribI3i",
"glVertexAttribI3iEXT",
"glVertexAttribI3iv",
"glVertexAttribI3ivEXT",
"glVertexAttribI3ui",
"glVertexAttribI3uiEXT",
"glVertexAttribI3uiv",
"glVertexAttribI3uivEXT",
"glVertexAttribI4bv",
"glVertexAttribI4bvEXT",
"glVertexAttribI4i",
"glVertexAttribI4iEXT",
"glVertexAttribI4iv",
"glVertexAttribI4ivEXT",
"glVertexAttribI4sv",
"glVertexAttribI4svEXT",
"glVertexAttribI4ubv",
"glVertexAttribI4ubvEXT",
"glVertexAttribI4ui",
"glVertexAttribI4uiEXT",
"glVertexAttribI4uiv",
"glVertexAttribI4uivEXT",
"glVertexAttribI4usv",
"glVertexAttribI4usvEXT",
"glVertexAttribIPointer",
"glVertexAttribIPointerEXT",
"glVertexAttribL1d",
"glVertexAttribL1dv",
"glVertexAttribL2d",
"glVertexAttribL2dv",
"glVertexAttribL3d",
"glVertexAttribL3dv",
"glVertexAttribL4d",
"glVertexAttribL4dv",
"glVertexAttribLPointer",
"glVertexAttribP1ui",
"glVertexAttribP1uiv",
"glVertexAttribP2ui",
"glVertexAttribP2uiv",
"glVertexAttribP3ui",
"glVertexAttribP3uiv",
"glVertexAttribP4ui",
"glVertexAttribP4uiv",
"glVertexAttribPointer",
"glVertexAttribPointerARB",
"glVertexBlendARB",
"glVertexPointer",
"glViewport",
"glViewportArrayv",
"glViewportIndexedf",
"glViewportIndexedfv",
"glWaitSync",
"glWeightPointerARB",
"glWeightbvARB",
"glWeightdvARB",
"glWeightfvARB",
"glWeightivARB",
"glWeightsvARB",
"glWeightubvARB",
"glWeightuivARB",
"glWeightusvARB",
"glWindowPos2d",
"glWindowPos2dARB",
"glWindowPos2dv",
"glWindowPos2dvARB",
"glWindowPos2f",
"glWindowPos2fARB",
"glWindowPos2fv",
"glWindowPos2fvARB",
"glWindowPos2i",
"glWindowPos2iARB",
"glWindowPos2iv",
"glWindowPos2ivARB",
"glWindowPos2s",
"glWindowPos2sARB",
"glWindowPos2sv",
"glWindowPos2svARB",
"glWindowPos3d",
"glWindowPos3dARB",
"glWindowPos3dv",
"glWindowPos3dvARB",
"glWindowPos3f",
"glWindowPos3fARB",
"glWindowPos3fv",
"glWindowPos3fvARB",
"glWindowPos3i",
"glWindowPos3iARB",
"glWindowPos3iv",
"glWindowPos3ivARB",
"glWindowPos3s",
"glWindowPos3sARB",
"glWindowPos3sv",
"glWindowPos3svARB",
};
static void report_missing_gl_function(int i);
static MAC void call_glAccum(GLenum a0, GLfloat a1) { if (!g_gl_functions[0]) { report_missing_gl_function(0); return; } ((void (WINAPI *)(GLenum, GLfloat))g_gl_functions[0])(a0, a1); }
static MAC void call_glActiveShaderProgram(GLuint a0, GLuint a1) { if (!g_gl_functions[1]) { report_missing_gl_function(1); return; } ((void (WINAPI *)(GLuint, GLuint))g_gl_functions[1])(a0, a1); }
static MAC void call_glActiveStencilFaceEXT(GLenum a0) { if (!g_gl_functions[2]) { report_missing_gl_function(2); return; } ((void (WINAPI *)(GLenum))g_gl_functions[2])(a0); }
static MAC void call_glActiveTexture(GLenum a0) { if (!g_gl_functions[3]) { report_missing_gl_function(3); return; } ((void (WINAPI *)(GLenum))g_gl_functions[3])(a0); }
static MAC void call_glActiveTextureARB(GLenum a0) { if (!g_gl_functions[4]) { report_missing_gl_function(4); return; } ((void (WINAPI *)(GLenum))g_gl_functions[4])(a0); }
static MAC void call_glAlphaFunc(GLenum a0, GLclampf a1) { if (!g_gl_functions[5]) { report_missing_gl_function(5); return; } ((void (WINAPI *)(GLenum, GLclampf))g_gl_functions[5])(a0, a1); }
static MAC GLboolean call_glAreTexturesResident(GLsizei a0, const void * a1, const void * a2) { if (!g_gl_functions[6]) { report_missing_gl_function(6); return 0; } return ((GLboolean (WINAPI *)(GLsizei, const void *, const void *))g_gl_functions[6])(a0, a1, a2); }
static MAC void call_glArrayElement(GLint a0) { if (!g_gl_functions[7]) { report_missing_gl_function(7); return; } ((void (WINAPI *)(GLint))g_gl_functions[7])(a0); }
static MAC void call_glAttachObjectARB(GLhandleARB a0, GLhandleARB a1) { if (!g_gl_functions[8]) { report_missing_gl_function(8); return; } ((void (WINAPI *)(GLhandleARB, GLhandleARB))g_gl_functions[8])(a0, a1); }
static MAC void call_glAttachShader(GLuint a0, GLuint a1) { if (!g_gl_functions[9]) { report_missing_gl_function(9); return; } ((void (WINAPI *)(GLuint, GLuint))g_gl_functions[9])(a0, a1); }
static MAC void call_glBegin(GLenum a0) { if (!g_gl_functions[10]) { report_missing_gl_function(10); return; } ((void (WINAPI *)(GLenum))g_gl_functions[10])(a0); }
static MAC void call_glBeginConditionalRender(GLuint a0, GLenum a1) { if (!g_gl_functions[11]) { report_missing_gl_function(11); return; } ((void (WINAPI *)(GLuint, GLenum))g_gl_functions[11])(a0, a1); }
static MAC void call_glBeginConditionalRenderNV(GLuint a0, GLenum a1) { if (!g_gl_functions[12]) { report_missing_gl_function(12); return; } ((void (WINAPI *)(GLuint, GLenum))g_gl_functions[12])(a0, a1); }
static MAC void call_glBeginQuery(GLenum a0, GLuint a1) { if (!g_gl_functions[13]) { report_missing_gl_function(13); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[13])(a0, a1); }
static MAC void call_glBeginQueryARB(GLenum a0, GLuint a1) { if (!g_gl_functions[14]) { report_missing_gl_function(14); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[14])(a0, a1); }
static MAC void call_glBeginQueryIndexed(GLenum a0, GLuint a1, GLuint a2) { if (!g_gl_functions[15]) { report_missing_gl_function(15); return; } ((void (WINAPI *)(GLenum, GLuint, GLuint))g_gl_functions[15])(a0, a1, a2); }
static MAC void call_glBeginTransformFeedback(GLenum a0) { if (!g_gl_functions[16]) { report_missing_gl_function(16); return; } ((void (WINAPI *)(GLenum))g_gl_functions[16])(a0); }
static MAC void call_glBeginTransformFeedbackEXT(GLenum a0) { if (!g_gl_functions[17]) { report_missing_gl_function(17); return; } ((void (WINAPI *)(GLenum))g_gl_functions[17])(a0); }
static MAC void call_glBindAttribLocation(GLuint a0, GLuint a1, const void * a2) { if (!g_gl_functions[18]) { report_missing_gl_function(18); return; } ((void (WINAPI *)(GLuint, GLuint, const void *))g_gl_functions[18])(a0, a1, a2); }
static MAC void call_glBindAttribLocationARB(GLhandleARB a0, GLuint a1, const void * a2) { if (!g_gl_functions[19]) { report_missing_gl_function(19); return; } ((void (WINAPI *)(GLhandleARB, GLuint, const void *))g_gl_functions[19])(a0, a1, a2); }
static MAC void call_glBindBuffer(GLenum a0, GLuint a1) { if (!g_gl_functions[20]) { report_missing_gl_function(20); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[20])(a0, a1); }
static MAC void call_glBindBufferARB(GLenum a0, GLuint a1) { if (!g_gl_functions[21]) { report_missing_gl_function(21); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[21])(a0, a1); }
static MAC void call_glBindBufferBase(GLenum a0, GLuint a1, GLuint a2) { if (!g_gl_functions[22]) { report_missing_gl_function(22); return; } ((void (WINAPI *)(GLenum, GLuint, GLuint))g_gl_functions[22])(a0, a1, a2); }
static MAC void call_glBindBufferBaseEXT(GLenum a0, GLuint a1, GLuint a2) { if (!g_gl_functions[23]) { report_missing_gl_function(23); return; } ((void (WINAPI *)(GLenum, GLuint, GLuint))g_gl_functions[23])(a0, a1, a2); }
static MAC void call_glBindBufferOffsetEXT(GLenum a0, GLuint a1, GLuint a2, GLintptr a3) { if (!g_gl_functions[24]) { report_missing_gl_function(24); return; } ((void (WINAPI *)(GLenum, GLuint, GLuint, GLintptr))g_gl_functions[24])(a0, a1, a2, a3); }
static MAC void call_glBindBufferRange(GLenum a0, GLuint a1, GLuint a2, GLintptr a3, GLsizeiptr a4) { if (!g_gl_functions[25]) { report_missing_gl_function(25); return; } ((void (WINAPI *)(GLenum, GLuint, GLuint, GLintptr, GLsizeiptr))g_gl_functions[25])(a0, a1, a2, a3, a4); }
static MAC void call_glBindBufferRangeEXT(GLenum a0, GLuint a1, GLuint a2, GLintptr a3, GLsizeiptr a4) { if (!g_gl_functions[26]) { report_missing_gl_function(26); return; } ((void (WINAPI *)(GLenum, GLuint, GLuint, GLintptr, GLsizeiptr))g_gl_functions[26])(a0, a1, a2, a3, a4); }
static MAC void call_glBindFragDataLocation(GLuint a0, GLuint a1, const void * a2) { if (!g_gl_functions[27]) { report_missing_gl_function(27); return; } ((void (WINAPI *)(GLuint, GLuint, const void *))g_gl_functions[27])(a0, a1, a2); }
static MAC void call_glBindFragDataLocationEXT(GLuint a0, GLuint a1, const void * a2) { if (!g_gl_functions[28]) { report_missing_gl_function(28); return; } ((void (WINAPI *)(GLuint, GLuint, const void *))g_gl_functions[28])(a0, a1, a2); }
static MAC void call_glBindFragDataLocationIndexed(GLuint a0, GLuint a1, GLuint a2, const void * a3) { if (!g_gl_functions[29]) { report_missing_gl_function(29); return; } ((void (WINAPI *)(GLuint, GLuint, GLuint, const void *))g_gl_functions[29])(a0, a1, a2, a3); }
static MAC void call_glBindFramebuffer(GLenum a0, GLuint a1) { if (!g_gl_functions[30]) { report_missing_gl_function(30); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[30])(a0, a1); }
static MAC void call_glBindFramebufferEXT(GLenum a0, GLuint a1) { if (!g_gl_functions[31]) { report_missing_gl_function(31); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[31])(a0, a1); }
static MAC void call_glBindProgramARB(GLenum a0, GLuint a1) { if (!g_gl_functions[32]) { report_missing_gl_function(32); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[32])(a0, a1); }
static MAC void call_glBindProgramPipeline(GLuint a0) { if (!g_gl_functions[33]) { report_missing_gl_function(33); return; } ((void (WINAPI *)(GLuint))g_gl_functions[33])(a0); }
static MAC void call_glBindRenderbuffer(GLenum a0, GLuint a1) { if (!g_gl_functions[34]) { report_missing_gl_function(34); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[34])(a0, a1); }
static MAC void call_glBindRenderbufferEXT(GLenum a0, GLuint a1) { if (!g_gl_functions[35]) { report_missing_gl_function(35); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[35])(a0, a1); }
static MAC void call_glBindSampler(GLuint a0, GLuint a1) { if (!g_gl_functions[36]) { report_missing_gl_function(36); return; } ((void (WINAPI *)(GLuint, GLuint))g_gl_functions[36])(a0, a1); }
static MAC void call_glBindTexture(GLenum a0, GLuint a1) { if (!g_gl_functions[37]) { report_missing_gl_function(37); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[37])(a0, a1); }
static MAC void call_glBindTransformFeedback(GLenum a0, GLuint a1) { if (!g_gl_functions[38]) { report_missing_gl_function(38); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[38])(a0, a1); }
static MAC void call_glBindVertexArray(GLuint a0) { if (!g_gl_functions[39]) { report_missing_gl_function(39); return; } ((void (WINAPI *)(GLuint))g_gl_functions[39])(a0); }
static MAC void call_glBindVertexArrayAPPLE(GLuint a0) { if (!g_gl_functions[40]) { report_missing_gl_function(40); return; } ((void (WINAPI *)(GLuint))g_gl_functions[40])(a0); }
static MAC void call_glBitmap(GLsizei a0, GLsizei a1, GLfloat a2, GLfloat a3, GLfloat a4, GLfloat a5, const void * a6) { if (!g_gl_functions[41]) { report_missing_gl_function(41); return; } ((void (WINAPI *)(GLsizei, GLsizei, GLfloat, GLfloat, GLfloat, GLfloat, const void *))g_gl_functions[41])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glBlendColor(GLfloat a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[42]) { report_missing_gl_function(42); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[42])(a0, a1, a2, a3); }
static MAC void call_glBlendColorEXT(GLfloat a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[43]) { report_missing_gl_function(43); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[43])(a0, a1, a2, a3); }
static MAC void call_glBlendEquation(GLenum a0) { if (!g_gl_functions[44]) { report_missing_gl_function(44); return; } ((void (WINAPI *)(GLenum))g_gl_functions[44])(a0); }
static MAC void call_glBlendEquationEXT(GLenum a0) { if (!g_gl_functions[45]) { report_missing_gl_function(45); return; } ((void (WINAPI *)(GLenum))g_gl_functions[45])(a0); }
static MAC void call_glBlendEquationSeparate(GLenum a0, GLenum a1) { if (!g_gl_functions[46]) { report_missing_gl_function(46); return; } ((void (WINAPI *)(GLenum, GLenum))g_gl_functions[46])(a0, a1); }
static MAC void call_glBlendEquationSeparateATI(GLenum a0, GLenum a1) { if (!g_gl_functions[47]) { report_missing_gl_function(47); return; } ((void (WINAPI *)(GLenum, GLenum))g_gl_functions[47])(a0, a1); }
static MAC void call_glBlendEquationSeparateEXT(GLenum a0, GLenum a1) { if (!g_gl_functions[48]) { report_missing_gl_function(48); return; } ((void (WINAPI *)(GLenum, GLenum))g_gl_functions[48])(a0, a1); }
static MAC void call_glBlendEquationSeparatei(GLuint a0, GLenum a1, GLenum a2) { if (!g_gl_functions[49]) { report_missing_gl_function(49); return; } ((void (WINAPI *)(GLuint, GLenum, GLenum))g_gl_functions[49])(a0, a1, a2); }
static MAC void call_glBlendEquationSeparateiARB(GLuint a0, GLenum a1, GLenum a2) { if (!g_gl_functions[50]) { report_missing_gl_function(50); return; } ((void (WINAPI *)(GLuint, GLenum, GLenum))g_gl_functions[50])(a0, a1, a2); }
static MAC void call_glBlendEquationi(GLuint a0, GLenum a1) { if (!g_gl_functions[51]) { report_missing_gl_function(51); return; } ((void (WINAPI *)(GLuint, GLenum))g_gl_functions[51])(a0, a1); }
static MAC void call_glBlendEquationiARB(GLuint a0, GLenum a1) { if (!g_gl_functions[52]) { report_missing_gl_function(52); return; } ((void (WINAPI *)(GLuint, GLenum))g_gl_functions[52])(a0, a1); }
static MAC void call_glBlendFunc(GLenum a0, GLenum a1) { if (!g_gl_functions[53]) { report_missing_gl_function(53); return; } ((void (WINAPI *)(GLenum, GLenum))g_gl_functions[53])(a0, a1); }
static MAC void call_glBlendFuncSeparate(GLenum a0, GLenum a1, GLenum a2, GLenum a3) { if (!g_gl_functions[54]) { report_missing_gl_function(54); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLenum))g_gl_functions[54])(a0, a1, a2, a3); }
static MAC void call_glBlendFuncSeparateEXT(GLenum a0, GLenum a1, GLenum a2, GLenum a3) { if (!g_gl_functions[55]) { report_missing_gl_function(55); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLenum))g_gl_functions[55])(a0, a1, a2, a3); }
static MAC void call_glBlendFuncSeparatei(GLuint a0, GLenum a1, GLenum a2, GLenum a3, GLenum a4) { if (!g_gl_functions[56]) { report_missing_gl_function(56); return; } ((void (WINAPI *)(GLuint, GLenum, GLenum, GLenum, GLenum))g_gl_functions[56])(a0, a1, a2, a3, a4); }
static MAC void call_glBlendFuncSeparateiARB(GLuint a0, GLenum a1, GLenum a2, GLenum a3, GLenum a4) { if (!g_gl_functions[57]) { report_missing_gl_function(57); return; } ((void (WINAPI *)(GLuint, GLenum, GLenum, GLenum, GLenum))g_gl_functions[57])(a0, a1, a2, a3, a4); }
static MAC void call_glBlendFunci(GLuint a0, GLenum a1, GLenum a2) { if (!g_gl_functions[58]) { report_missing_gl_function(58); return; } ((void (WINAPI *)(GLuint, GLenum, GLenum))g_gl_functions[58])(a0, a1, a2); }
static MAC void call_glBlendFunciARB(GLuint a0, GLenum a1, GLenum a2) { if (!g_gl_functions[59]) { report_missing_gl_function(59); return; } ((void (WINAPI *)(GLuint, GLenum, GLenum))g_gl_functions[59])(a0, a1, a2); }
static MAC void call_glBlitFramebuffer(GLint a0, GLint a1, GLint a2, GLint a3, GLint a4, GLint a5, GLint a6, GLint a7, GLbitfield a8, GLenum a9) { if (!g_gl_functions[60]) { report_missing_gl_function(60); return; } ((void (WINAPI *)(GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum))g_gl_functions[60])(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9); }
static MAC void call_glBlitFramebufferEXT(GLint a0, GLint a1, GLint a2, GLint a3, GLint a4, GLint a5, GLint a6, GLint a7, GLbitfield a8, GLenum a9) { if (!g_gl_functions[61]) { report_missing_gl_function(61); return; } ((void (WINAPI *)(GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum))g_gl_functions[61])(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9); }
static MAC void call_glBufferData(GLenum a0, GLsizeiptr a1, const void * a2, GLenum a3) { if (!g_gl_functions[62]) { report_missing_gl_function(62); return; } ((void (WINAPI *)(GLenum, GLsizeiptr, const void *, GLenum))g_gl_functions[62])(a0, a1, a2, a3); }
static MAC void call_glBufferDataARB(GLenum a0, GLsizeiptrARB a1, const void * a2, GLenum a3) { if (!g_gl_functions[63]) { report_missing_gl_function(63); return; } ((void (WINAPI *)(GLenum, GLsizeiptrARB, const void *, GLenum))g_gl_functions[63])(a0, a1, a2, a3); }
static MAC void call_glBufferParameteriAPPLE(GLenum a0, GLenum a1, GLint a2) { if (!g_gl_functions[64]) { report_missing_gl_function(64); return; } ((void (WINAPI *)(GLenum, GLenum, GLint))g_gl_functions[64])(a0, a1, a2); }
static MAC void call_glBufferSubData(GLenum a0, GLintptr a1, GLsizeiptr a2, const void * a3) { if (!g_gl_functions[65]) { report_missing_gl_function(65); return; } ((void (WINAPI *)(GLenum, GLintptr, GLsizeiptr, const void *))g_gl_functions[65])(a0, a1, a2, a3); }
static MAC void call_glBufferSubDataARB(GLenum a0, GLintptrARB a1, GLsizeiptrARB a2, const void * a3) { if (!g_gl_functions[66]) { report_missing_gl_function(66); return; } ((void (WINAPI *)(GLenum, GLintptrARB, GLsizeiptrARB, const void *))g_gl_functions[66])(a0, a1, a2, a3); }
static MAC void call_glCallList(GLuint a0) { if (!g_gl_functions[67]) { report_missing_gl_function(67); return; } ((void (WINAPI *)(GLuint))g_gl_functions[67])(a0); }
static MAC void call_glCallLists(GLsizei a0, GLenum a1, const void * a2) { if (!g_gl_functions[68]) { report_missing_gl_function(68); return; } ((void (WINAPI *)(GLsizei, GLenum, const void *))g_gl_functions[68])(a0, a1, a2); }
static MAC GLenum call_glCheckFramebufferStatus(GLenum a0) { if (!g_gl_functions[69]) { report_missing_gl_function(69); return 0; } return ((GLenum (WINAPI *)(GLenum))g_gl_functions[69])(a0); }
static MAC GLenum call_glCheckFramebufferStatusEXT(GLenum a0) { if (!g_gl_functions[70]) { report_missing_gl_function(70); return 0; } return ((GLenum (WINAPI *)(GLenum))g_gl_functions[70])(a0); }
static MAC void call_glClampColor(GLenum a0, GLenum a1) { if (!g_gl_functions[71]) { report_missing_gl_function(71); return; } ((void (WINAPI *)(GLenum, GLenum))g_gl_functions[71])(a0, a1); }
static MAC void call_glClampColorARB(GLenum a0, GLenum a1) { if (!g_gl_functions[72]) { report_missing_gl_function(72); return; } ((void (WINAPI *)(GLenum, GLenum))g_gl_functions[72])(a0, a1); }
static MAC void call_glClear(GLbitfield a0) { if (!g_gl_functions[73]) { report_missing_gl_function(73); return; } ((void (WINAPI *)(GLbitfield))g_gl_functions[73])(a0); }
static MAC void call_glClearAccum(GLfloat a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[74]) { report_missing_gl_function(74); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[74])(a0, a1, a2, a3); }
static MAC void call_glClearBufferfi(GLenum a0, GLint a1, GLfloat a2, GLint a3) { if (!g_gl_functions[75]) { report_missing_gl_function(75); return; } ((void (WINAPI *)(GLenum, GLint, GLfloat, GLint))g_gl_functions[75])(a0, a1, a2, a3); }
static MAC void call_glClearBufferfv(GLenum a0, GLint a1, const void * a2) { if (!g_gl_functions[76]) { report_missing_gl_function(76); return; } ((void (WINAPI *)(GLenum, GLint, const void *))g_gl_functions[76])(a0, a1, a2); }
static MAC void call_glClearBufferiv(GLenum a0, GLint a1, const void * a2) { if (!g_gl_functions[77]) { report_missing_gl_function(77); return; } ((void (WINAPI *)(GLenum, GLint, const void *))g_gl_functions[77])(a0, a1, a2); }
static MAC void call_glClearBufferuiv(GLenum a0, GLint a1, const void * a2) { if (!g_gl_functions[78]) { report_missing_gl_function(78); return; } ((void (WINAPI *)(GLenum, GLint, const void *))g_gl_functions[78])(a0, a1, a2); }
static MAC void call_glClearColor(GLclampf a0, GLclampf a1, GLclampf a2, GLclampf a3) { if (!g_gl_functions[79]) { report_missing_gl_function(79); return; } ((void (WINAPI *)(GLclampf, GLclampf, GLclampf, GLclampf))g_gl_functions[79])(a0, a1, a2, a3); }
static MAC void call_glClearColorIiEXT(GLint a0, GLint a1, GLint a2, GLint a3) { if (!g_gl_functions[80]) { report_missing_gl_function(80); return; } ((void (WINAPI *)(GLint, GLint, GLint, GLint))g_gl_functions[80])(a0, a1, a2, a3); }
static MAC void call_glClearColorIuiEXT(GLuint a0, GLuint a1, GLuint a2, GLuint a3) { if (!g_gl_functions[81]) { report_missing_gl_function(81); return; } ((void (WINAPI *)(GLuint, GLuint, GLuint, GLuint))g_gl_functions[81])(a0, a1, a2, a3); }
static MAC void call_glClearDepth(GLclampd a0) { if (!g_gl_functions[82]) { report_missing_gl_function(82); return; } ((void (WINAPI *)(GLclampd))g_gl_functions[82])(a0); }
static MAC void call_glClearDepthf(GLfloat a0) { if (!g_gl_functions[83]) { report_missing_gl_function(83); return; } ((void (WINAPI *)(GLfloat))g_gl_functions[83])(a0); }
static MAC void call_glClearIndex(GLfloat a0) { if (!g_gl_functions[84]) { report_missing_gl_function(84); return; } ((void (WINAPI *)(GLfloat))g_gl_functions[84])(a0); }
static MAC void call_glClearStencil(GLint a0) { if (!g_gl_functions[85]) { report_missing_gl_function(85); return; } ((void (WINAPI *)(GLint))g_gl_functions[85])(a0); }
static MAC void call_glClientActiveTexture(GLenum a0) { if (!g_gl_functions[86]) { report_missing_gl_function(86); return; } ((void (WINAPI *)(GLenum))g_gl_functions[86])(a0); }
static MAC void call_glClientActiveTextureARB(GLenum a0) { if (!g_gl_functions[87]) { report_missing_gl_function(87); return; } ((void (WINAPI *)(GLenum))g_gl_functions[87])(a0); }
static MAC GLenum call_glClientWaitSync(GLsync a0, GLbitfield a1, GLuint64 a2) { if (!g_gl_functions[88]) { report_missing_gl_function(88); return 0; } return ((GLenum (WINAPI *)(GLsync, GLbitfield, GLuint64))g_gl_functions[88])(a0, a1, a2); }
static MAC void call_glClipPlane(GLenum a0, const void * a1) { if (!g_gl_functions[89]) { report_missing_gl_function(89); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[89])(a0, a1); }
static MAC void call_glColor3b(GLbyte a0, GLbyte a1, GLbyte a2) { if (!g_gl_functions[90]) { report_missing_gl_function(90); return; } ((void (WINAPI *)(GLbyte, GLbyte, GLbyte))g_gl_functions[90])(a0, a1, a2); }
static MAC void call_glColor3bv(const void * a0) { if (!g_gl_functions[91]) { report_missing_gl_function(91); return; } ((void (WINAPI *)(const void *))g_gl_functions[91])(a0); }
static MAC void call_glColor3d(GLdouble a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[92]) { report_missing_gl_function(92); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble))g_gl_functions[92])(a0, a1, a2); }
static MAC void call_glColor3dv(const void * a0) { if (!g_gl_functions[93]) { report_missing_gl_function(93); return; } ((void (WINAPI *)(const void *))g_gl_functions[93])(a0); }
static MAC void call_glColor3f(GLfloat a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[94]) { report_missing_gl_function(94); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat))g_gl_functions[94])(a0, a1, a2); }
static MAC void call_glColor3fv(const void * a0) { if (!g_gl_functions[95]) { report_missing_gl_function(95); return; } ((void (WINAPI *)(const void *))g_gl_functions[95])(a0); }
static MAC void call_glColor3i(GLint a0, GLint a1, GLint a2) { if (!g_gl_functions[96]) { report_missing_gl_function(96); return; } ((void (WINAPI *)(GLint, GLint, GLint))g_gl_functions[96])(a0, a1, a2); }
static MAC void call_glColor3iv(const void * a0) { if (!g_gl_functions[97]) { report_missing_gl_function(97); return; } ((void (WINAPI *)(const void *))g_gl_functions[97])(a0); }
static MAC void call_glColor3s(GLshort a0, GLshort a1, GLshort a2) { if (!g_gl_functions[98]) { report_missing_gl_function(98); return; } ((void (WINAPI *)(GLshort, GLshort, GLshort))g_gl_functions[98])(a0, a1, a2); }
static MAC void call_glColor3sv(const void * a0) { if (!g_gl_functions[99]) { report_missing_gl_function(99); return; } ((void (WINAPI *)(const void *))g_gl_functions[99])(a0); }
static MAC void call_glColor3ub(GLubyte a0, GLubyte a1, GLubyte a2) { if (!g_gl_functions[100]) { report_missing_gl_function(100); return; } ((void (WINAPI *)(GLubyte, GLubyte, GLubyte))g_gl_functions[100])(a0, a1, a2); }
static MAC void call_glColor3ubv(const void * a0) { if (!g_gl_functions[101]) { report_missing_gl_function(101); return; } ((void (WINAPI *)(const void *))g_gl_functions[101])(a0); }
static MAC void call_glColor3ui(GLuint a0, GLuint a1, GLuint a2) { if (!g_gl_functions[102]) { report_missing_gl_function(102); return; } ((void (WINAPI *)(GLuint, GLuint, GLuint))g_gl_functions[102])(a0, a1, a2); }
static MAC void call_glColor3uiv(const void * a0) { if (!g_gl_functions[103]) { report_missing_gl_function(103); return; } ((void (WINAPI *)(const void *))g_gl_functions[103])(a0); }
static MAC void call_glColor3us(GLushort a0, GLushort a1, GLushort a2) { if (!g_gl_functions[104]) { report_missing_gl_function(104); return; } ((void (WINAPI *)(GLushort, GLushort, GLushort))g_gl_functions[104])(a0, a1, a2); }
static MAC void call_glColor3usv(const void * a0) { if (!g_gl_functions[105]) { report_missing_gl_function(105); return; } ((void (WINAPI *)(const void *))g_gl_functions[105])(a0); }
static MAC void call_glColor4b(GLbyte a0, GLbyte a1, GLbyte a2, GLbyte a3) { if (!g_gl_functions[106]) { report_missing_gl_function(106); return; } ((void (WINAPI *)(GLbyte, GLbyte, GLbyte, GLbyte))g_gl_functions[106])(a0, a1, a2, a3); }
static MAC void call_glColor4bv(const void * a0) { if (!g_gl_functions[107]) { report_missing_gl_function(107); return; } ((void (WINAPI *)(const void *))g_gl_functions[107])(a0); }
static MAC void call_glColor4d(GLdouble a0, GLdouble a1, GLdouble a2, GLdouble a3) { if (!g_gl_functions[108]) { report_missing_gl_function(108); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[108])(a0, a1, a2, a3); }
static MAC void call_glColor4dv(const void * a0) { if (!g_gl_functions[109]) { report_missing_gl_function(109); return; } ((void (WINAPI *)(const void *))g_gl_functions[109])(a0); }
static MAC void call_glColor4f(GLfloat a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[110]) { report_missing_gl_function(110); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[110])(a0, a1, a2, a3); }
static MAC void call_glColor4fv(const void * a0) { if (!g_gl_functions[111]) { report_missing_gl_function(111); return; } ((void (WINAPI *)(const void *))g_gl_functions[111])(a0); }
static MAC void call_glColor4i(GLint a0, GLint a1, GLint a2, GLint a3) { if (!g_gl_functions[112]) { report_missing_gl_function(112); return; } ((void (WINAPI *)(GLint, GLint, GLint, GLint))g_gl_functions[112])(a0, a1, a2, a3); }
static MAC void call_glColor4iv(const void * a0) { if (!g_gl_functions[113]) { report_missing_gl_function(113); return; } ((void (WINAPI *)(const void *))g_gl_functions[113])(a0); }
static MAC void call_glColor4s(GLshort a0, GLshort a1, GLshort a2, GLshort a3) { if (!g_gl_functions[114]) { report_missing_gl_function(114); return; } ((void (WINAPI *)(GLshort, GLshort, GLshort, GLshort))g_gl_functions[114])(a0, a1, a2, a3); }
static MAC void call_glColor4sv(const void * a0) { if (!g_gl_functions[115]) { report_missing_gl_function(115); return; } ((void (WINAPI *)(const void *))g_gl_functions[115])(a0); }
static MAC void call_glColor4ub(GLubyte a0, GLubyte a1, GLubyte a2, GLubyte a3) { if (!g_gl_functions[116]) { report_missing_gl_function(116); return; } ((void (WINAPI *)(GLubyte, GLubyte, GLubyte, GLubyte))g_gl_functions[116])(a0, a1, a2, a3); }
static MAC void call_glColor4ubv(const void * a0) { if (!g_gl_functions[117]) { report_missing_gl_function(117); return; } ((void (WINAPI *)(const void *))g_gl_functions[117])(a0); }
static MAC void call_glColor4ui(GLuint a0, GLuint a1, GLuint a2, GLuint a3) { if (!g_gl_functions[118]) { report_missing_gl_function(118); return; } ((void (WINAPI *)(GLuint, GLuint, GLuint, GLuint))g_gl_functions[118])(a0, a1, a2, a3); }
static MAC void call_glColor4uiv(const void * a0) { if (!g_gl_functions[119]) { report_missing_gl_function(119); return; } ((void (WINAPI *)(const void *))g_gl_functions[119])(a0); }
static MAC void call_glColor4us(GLushort a0, GLushort a1, GLushort a2, GLushort a3) { if (!g_gl_functions[120]) { report_missing_gl_function(120); return; } ((void (WINAPI *)(GLushort, GLushort, GLushort, GLushort))g_gl_functions[120])(a0, a1, a2, a3); }
static MAC void call_glColor4usv(const void * a0) { if (!g_gl_functions[121]) { report_missing_gl_function(121); return; } ((void (WINAPI *)(const void *))g_gl_functions[121])(a0); }
static MAC void call_glColorMask(GLboolean a0, GLboolean a1, GLboolean a2, GLboolean a3) { if (!g_gl_functions[122]) { report_missing_gl_function(122); return; } ((void (WINAPI *)(GLboolean, GLboolean, GLboolean, GLboolean))g_gl_functions[122])(a0, a1, a2, a3); }
static MAC void call_glColorMaskIndexedEXT(GLuint a0, GLboolean a1, GLboolean a2, GLboolean a3, GLboolean a4) { if (!g_gl_functions[123]) { report_missing_gl_function(123); return; } ((void (WINAPI *)(GLuint, GLboolean, GLboolean, GLboolean, GLboolean))g_gl_functions[123])(a0, a1, a2, a3, a4); }
static MAC void call_glColorMaski(GLuint a0, GLboolean a1, GLboolean a2, GLboolean a3, GLboolean a4) { if (!g_gl_functions[124]) { report_missing_gl_function(124); return; } ((void (WINAPI *)(GLuint, GLboolean, GLboolean, GLboolean, GLboolean))g_gl_functions[124])(a0, a1, a2, a3, a4); }
static MAC void call_glColorMaterial(GLenum a0, GLenum a1) { if (!g_gl_functions[125]) { report_missing_gl_function(125); return; } ((void (WINAPI *)(GLenum, GLenum))g_gl_functions[125])(a0, a1); }
static MAC void call_glColorPointer(GLint a0, GLenum a1, GLsizei a2, const void * a3) { if (!g_gl_functions[126]) { report_missing_gl_function(126); return; } ((void (WINAPI *)(GLint, GLenum, GLsizei, const void *))g_gl_functions[126])(a0, a1, a2, a3); }
static MAC void call_glColorSubTable(GLenum a0, GLsizei a1, GLsizei a2, GLenum a3, GLenum a4, const void * a5) { if (!g_gl_functions[127]) { report_missing_gl_function(127); return; } ((void (WINAPI *)(GLenum, GLsizei, GLsizei, GLenum, GLenum, const void *))g_gl_functions[127])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glColorSubTableEXT(GLenum a0, GLsizei a1, GLsizei a2, GLenum a3, GLenum a4, const void * a5) { if (!g_gl_functions[128]) { report_missing_gl_function(128); return; } ((void (WINAPI *)(GLenum, GLsizei, GLsizei, GLenum, GLenum, const void *))g_gl_functions[128])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glColorTable(GLenum a0, GLenum a1, GLsizei a2, GLenum a3, GLenum a4, const void * a5) { if (!g_gl_functions[129]) { report_missing_gl_function(129); return; } ((void (WINAPI *)(GLenum, GLenum, GLsizei, GLenum, GLenum, const void *))g_gl_functions[129])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glColorTableEXT(GLenum a0, GLenum a1, GLsizei a2, GLenum a3, GLenum a4, const void * a5) { if (!g_gl_functions[130]) { report_missing_gl_function(130); return; } ((void (WINAPI *)(GLenum, GLenum, GLsizei, GLenum, GLenum, const void *))g_gl_functions[130])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glColorTableParameterfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[131]) { report_missing_gl_function(131); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[131])(a0, a1, a2); }
static MAC void call_glColorTableParameteriv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[132]) { report_missing_gl_function(132); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[132])(a0, a1, a2); }
static MAC void call_glCombinerInputNV(GLenum a0, GLenum a1, GLenum a2, GLenum a3, GLenum a4, GLenum a5) { if (!g_gl_functions[133]) { report_missing_gl_function(133); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLenum, GLenum, GLenum))g_gl_functions[133])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glCombinerOutputNV(GLenum a0, GLenum a1, GLenum a2, GLenum a3, GLenum a4, GLenum a5, GLenum a6, GLboolean a7, GLboolean a8, GLboolean a9) { if (!g_gl_functions[134]) { report_missing_gl_function(134); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLenum, GLenum, GLenum, GLenum, GLboolean, GLboolean, GLboolean))g_gl_functions[134])(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9); }
static MAC void call_glCombinerParameterfNV(GLenum a0, GLfloat a1) { if (!g_gl_functions[135]) { report_missing_gl_function(135); return; } ((void (WINAPI *)(GLenum, GLfloat))g_gl_functions[135])(a0, a1); }
static MAC void call_glCombinerParameterfvNV(GLenum a0, const void * a1) { if (!g_gl_functions[136]) { report_missing_gl_function(136); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[136])(a0, a1); }
static MAC void call_glCombinerParameteriNV(GLenum a0, GLint a1) { if (!g_gl_functions[137]) { report_missing_gl_function(137); return; } ((void (WINAPI *)(GLenum, GLint))g_gl_functions[137])(a0, a1); }
static MAC void call_glCombinerParameterivNV(GLenum a0, const void * a1) { if (!g_gl_functions[138]) { report_missing_gl_function(138); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[138])(a0, a1); }
static MAC void call_glCombinerStageParameterfvNV(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[139]) { report_missing_gl_function(139); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[139])(a0, a1, a2); }
static MAC void call_glCompileShader(GLuint a0) { if (!g_gl_functions[140]) { report_missing_gl_function(140); return; } ((void (WINAPI *)(GLuint))g_gl_functions[140])(a0); }
static MAC void call_glCompileShaderARB(GLhandleARB a0) { if (!g_gl_functions[141]) { report_missing_gl_function(141); return; } ((void (WINAPI *)(GLhandleARB))g_gl_functions[141])(a0); }
static MAC void call_glCompileShaderIncludeARB(GLuint a0, GLsizei a1, const void * a2, const void * a3) { if (!g_gl_functions[142]) { report_missing_gl_function(142); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *, const void *))g_gl_functions[142])(a0, a1, a2, a3); }
static MAC void call_glCompressedTexImage1D(GLenum a0, GLint a1, GLenum a2, GLsizei a3, GLint a4, GLsizei a5, const void * a6) { if (!g_gl_functions[143]) { report_missing_gl_function(143); return; } ((void (WINAPI *)(GLenum, GLint, GLenum, GLsizei, GLint, GLsizei, const void *))g_gl_functions[143])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glCompressedTexImage1DARB(GLenum a0, GLint a1, GLenum a2, GLsizei a3, GLint a4, GLsizei a5, const void * a6) { if (!g_gl_functions[144]) { report_missing_gl_function(144); return; } ((void (WINAPI *)(GLenum, GLint, GLenum, GLsizei, GLint, GLsizei, const void *))g_gl_functions[144])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glCompressedTexImage2D(GLenum a0, GLint a1, GLenum a2, GLsizei a3, GLsizei a4, GLint a5, GLsizei a6, const void * a7) { if (!g_gl_functions[145]) { report_missing_gl_function(145); return; } ((void (WINAPI *)(GLenum, GLint, GLenum, GLsizei, GLsizei, GLint, GLsizei, const void *))g_gl_functions[145])(a0, a1, a2, a3, a4, a5, a6, a7); }
static MAC void call_glCompressedTexImage2DARB(GLenum a0, GLint a1, GLenum a2, GLsizei a3, GLsizei a4, GLint a5, GLsizei a6, const void * a7) { if (!g_gl_functions[146]) { report_missing_gl_function(146); return; } ((void (WINAPI *)(GLenum, GLint, GLenum, GLsizei, GLsizei, GLint, GLsizei, const void *))g_gl_functions[146])(a0, a1, a2, a3, a4, a5, a6, a7); }
static MAC void call_glCompressedTexImage3D(GLenum a0, GLint a1, GLenum a2, GLsizei a3, GLsizei a4, GLsizei a5, GLint a6, GLsizei a7, const void * a8) { if (!g_gl_functions[147]) { report_missing_gl_function(147); return; } ((void (WINAPI *)(GLenum, GLint, GLenum, GLsizei, GLsizei, GLsizei, GLint, GLsizei, const void *))g_gl_functions[147])(a0, a1, a2, a3, a4, a5, a6, a7, a8); }
static MAC void call_glCompressedTexImage3DARB(GLenum a0, GLint a1, GLenum a2, GLsizei a3, GLsizei a4, GLsizei a5, GLint a6, GLsizei a7, const void * a8) { if (!g_gl_functions[148]) { report_missing_gl_function(148); return; } ((void (WINAPI *)(GLenum, GLint, GLenum, GLsizei, GLsizei, GLsizei, GLint, GLsizei, const void *))g_gl_functions[148])(a0, a1, a2, a3, a4, a5, a6, a7, a8); }
static MAC void call_glCompressedTexSubImage1D(GLenum a0, GLint a1, GLint a2, GLsizei a3, GLenum a4, GLsizei a5, const void * a6) { if (!g_gl_functions[149]) { report_missing_gl_function(149); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLsizei, GLenum, GLsizei, const void *))g_gl_functions[149])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glCompressedTexSubImage1DARB(GLenum a0, GLint a1, GLint a2, GLsizei a3, GLenum a4, GLsizei a5, const void * a6) { if (!g_gl_functions[150]) { report_missing_gl_function(150); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLsizei, GLenum, GLsizei, const void *))g_gl_functions[150])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glCompressedTexSubImage2D(GLenum a0, GLint a1, GLint a2, GLint a3, GLsizei a4, GLsizei a5, GLenum a6, GLsizei a7, const void * a8) { if (!g_gl_functions[151]) { report_missing_gl_function(151); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLsizei, const void *))g_gl_functions[151])(a0, a1, a2, a3, a4, a5, a6, a7, a8); }
static MAC void call_glCompressedTexSubImage2DARB(GLenum a0, GLint a1, GLint a2, GLint a3, GLsizei a4, GLsizei a5, GLenum a6, GLsizei a7, const void * a8) { if (!g_gl_functions[152]) { report_missing_gl_function(152); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLsizei, const void *))g_gl_functions[152])(a0, a1, a2, a3, a4, a5, a6, a7, a8); }
static MAC void call_glCompressedTexSubImage3D(GLenum a0, GLint a1, GLint a2, GLint a3, GLint a4, GLsizei a5, GLsizei a6, GLsizei a7, GLenum a8, GLsizei a9, const void * a10) { if (!g_gl_functions[153]) { report_missing_gl_function(153); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLint, GLint, GLsizei, GLsizei, GLsizei, GLenum, GLsizei, const void *))g_gl_functions[153])(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10); }
static MAC void call_glCompressedTexSubImage3DARB(GLenum a0, GLint a1, GLint a2, GLint a3, GLint a4, GLsizei a5, GLsizei a6, GLsizei a7, GLenum a8, GLsizei a9, const void * a10) { if (!g_gl_functions[154]) { report_missing_gl_function(154); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLint, GLint, GLsizei, GLsizei, GLsizei, GLenum, GLsizei, const void *))g_gl_functions[154])(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10); }
static MAC void call_glConvolutionFilter1D(GLenum a0, GLenum a1, GLsizei a2, GLenum a3, GLenum a4, const void * a5) { if (!g_gl_functions[155]) { report_missing_gl_function(155); return; } ((void (WINAPI *)(GLenum, GLenum, GLsizei, GLenum, GLenum, const void *))g_gl_functions[155])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glConvolutionFilter2D(GLenum a0, GLenum a1, GLsizei a2, GLsizei a3, GLenum a4, GLenum a5, const void * a6) { if (!g_gl_functions[156]) { report_missing_gl_function(156); return; } ((void (WINAPI *)(GLenum, GLenum, GLsizei, GLsizei, GLenum, GLenum, const void *))g_gl_functions[156])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glConvolutionParameterf(GLenum a0, GLenum a1, GLfloat a2) { if (!g_gl_functions[157]) { report_missing_gl_function(157); return; } ((void (WINAPI *)(GLenum, GLenum, GLfloat))g_gl_functions[157])(a0, a1, a2); }
static MAC void call_glConvolutionParameterfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[158]) { report_missing_gl_function(158); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[158])(a0, a1, a2); }
static MAC void call_glConvolutionParameteri(GLenum a0, GLenum a1, GLint a2) { if (!g_gl_functions[159]) { report_missing_gl_function(159); return; } ((void (WINAPI *)(GLenum, GLenum, GLint))g_gl_functions[159])(a0, a1, a2); }
static MAC void call_glConvolutionParameteriv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[160]) { report_missing_gl_function(160); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[160])(a0, a1, a2); }
static MAC void call_glCopyBufferSubData(GLenum a0, GLenum a1, GLintptr a2, GLintptr a3, GLsizeiptr a4) { if (!g_gl_functions[161]) { report_missing_gl_function(161); return; } ((void (WINAPI *)(GLenum, GLenum, GLintptr, GLintptr, GLsizeiptr))g_gl_functions[161])(a0, a1, a2, a3, a4); }
static MAC void call_glCopyColorSubTable(GLenum a0, GLsizei a1, GLint a2, GLint a3, GLsizei a4) { if (!g_gl_functions[162]) { report_missing_gl_function(162); return; } ((void (WINAPI *)(GLenum, GLsizei, GLint, GLint, GLsizei))g_gl_functions[162])(a0, a1, a2, a3, a4); }
static MAC void call_glCopyColorTable(GLenum a0, GLenum a1, GLint a2, GLint a3, GLsizei a4) { if (!g_gl_functions[163]) { report_missing_gl_function(163); return; } ((void (WINAPI *)(GLenum, GLenum, GLint, GLint, GLsizei))g_gl_functions[163])(a0, a1, a2, a3, a4); }
static MAC void call_glCopyConvolutionFilter1D(GLenum a0, GLenum a1, GLint a2, GLint a3, GLsizei a4) { if (!g_gl_functions[164]) { report_missing_gl_function(164); return; } ((void (WINAPI *)(GLenum, GLenum, GLint, GLint, GLsizei))g_gl_functions[164])(a0, a1, a2, a3, a4); }
static MAC void call_glCopyConvolutionFilter2D(GLenum a0, GLenum a1, GLint a2, GLint a3, GLsizei a4, GLsizei a5) { if (!g_gl_functions[165]) { report_missing_gl_function(165); return; } ((void (WINAPI *)(GLenum, GLenum, GLint, GLint, GLsizei, GLsizei))g_gl_functions[165])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glCopyPixels(GLint a0, GLint a1, GLsizei a2, GLsizei a3, GLenum a4) { if (!g_gl_functions[166]) { report_missing_gl_function(166); return; } ((void (WINAPI *)(GLint, GLint, GLsizei, GLsizei, GLenum))g_gl_functions[166])(a0, a1, a2, a3, a4); }
static MAC void call_glCopyTexImage1D(GLenum a0, GLint a1, GLenum a2, GLint a3, GLint a4, GLsizei a5, GLint a6) { if (!g_gl_functions[167]) { report_missing_gl_function(167); return; } ((void (WINAPI *)(GLenum, GLint, GLenum, GLint, GLint, GLsizei, GLint))g_gl_functions[167])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glCopyTexImage2D(GLenum a0, GLint a1, GLenum a2, GLint a3, GLint a4, GLsizei a5, GLsizei a6, GLint a7) { if (!g_gl_functions[168]) { report_missing_gl_function(168); return; } ((void (WINAPI *)(GLenum, GLint, GLenum, GLint, GLint, GLsizei, GLsizei, GLint))g_gl_functions[168])(a0, a1, a2, a3, a4, a5, a6, a7); }
static MAC void call_glCopyTexSubImage1D(GLenum a0, GLint a1, GLint a2, GLint a3, GLint a4, GLsizei a5) { if (!g_gl_functions[169]) { report_missing_gl_function(169); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLint, GLint, GLsizei))g_gl_functions[169])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glCopyTexSubImage2D(GLenum a0, GLint a1, GLint a2, GLint a3, GLint a4, GLint a5, GLsizei a6, GLsizei a7) { if (!g_gl_functions[170]) { report_missing_gl_function(170); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLint, GLint, GLint, GLsizei, GLsizei))g_gl_functions[170])(a0, a1, a2, a3, a4, a5, a6, a7); }
static MAC void call_glCopyTexSubImage3D(GLenum a0, GLint a1, GLint a2, GLint a3, GLint a4, GLint a5, GLint a6, GLsizei a7, GLsizei a8) { if (!g_gl_functions[171]) { report_missing_gl_function(171); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLint, GLint, GLint, GLint, GLsizei, GLsizei))g_gl_functions[171])(a0, a1, a2, a3, a4, a5, a6, a7, a8); }
static MAC GLuint call_glCreateProgram(void) { if (!g_gl_functions[172]) { report_missing_gl_function(172); return 0; } return ((GLuint (WINAPI *)(void))g_gl_functions[172])(); }
static MAC GLhandleARB call_glCreateProgramObjectARB(void) { if (!g_gl_functions[173]) { report_missing_gl_function(173); return 0; } return ((GLhandleARB (WINAPI *)(void))g_gl_functions[173])(); }
static MAC GLuint call_glCreateShader(GLenum a0) { if (!g_gl_functions[174]) { report_missing_gl_function(174); return 0; } return ((GLuint (WINAPI *)(GLenum))g_gl_functions[174])(a0); }
static MAC GLhandleARB call_glCreateShaderObjectARB(GLenum a0) { if (!g_gl_functions[175]) { report_missing_gl_function(175); return 0; } return ((GLhandleARB (WINAPI *)(GLenum))g_gl_functions[175])(a0); }
static MAC GLuint call_glCreateShaderProgramv(GLenum a0, GLsizei a1, const void * a2) { if (!g_gl_functions[176]) { report_missing_gl_function(176); return 0; } return ((GLuint (WINAPI *)(GLenum, GLsizei, const void *))g_gl_functions[176])(a0, a1, a2); }
static MAC void call_glCullFace(GLenum a0) { if (!g_gl_functions[177]) { report_missing_gl_function(177); return; } ((void (WINAPI *)(GLenum))g_gl_functions[177])(a0); }
static MAC void call_glDeleteBuffers(GLsizei a0, const void * a1) { if (!g_gl_functions[178]) { report_missing_gl_function(178); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[178])(a0, a1); }
static MAC void call_glDeleteBuffersARB(GLsizei a0, const void * a1) { if (!g_gl_functions[179]) { report_missing_gl_function(179); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[179])(a0, a1); }
static MAC void call_glDeleteFencesAPPLE(GLsizei a0, const void * a1) { if (!g_gl_functions[180]) { report_missing_gl_function(180); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[180])(a0, a1); }
static MAC void call_glDeleteFramebuffers(GLsizei a0, const void * a1) { if (!g_gl_functions[181]) { report_missing_gl_function(181); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[181])(a0, a1); }
static MAC void call_glDeleteFramebuffersEXT(GLsizei a0, const void * a1) { if (!g_gl_functions[182]) { report_missing_gl_function(182); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[182])(a0, a1); }
static MAC void call_glDeleteLists(GLuint a0, GLsizei a1) { if (!g_gl_functions[183]) { report_missing_gl_function(183); return; } ((void (WINAPI *)(GLuint, GLsizei))g_gl_functions[183])(a0, a1); }
static MAC void call_glDeleteNamedStringARB(GLint a0, const void * a1) { if (!g_gl_functions[184]) { report_missing_gl_function(184); return; } ((void (WINAPI *)(GLint, const void *))g_gl_functions[184])(a0, a1); }
static MAC void call_glDeleteObjectARB(GLhandleARB a0) { if (!g_gl_functions[185]) { report_missing_gl_function(185); return; } ((void (WINAPI *)(GLhandleARB))g_gl_functions[185])(a0); }
static MAC void call_glDeleteProgram(GLuint a0) { if (!g_gl_functions[186]) { report_missing_gl_function(186); return; } ((void (WINAPI *)(GLuint))g_gl_functions[186])(a0); }
static MAC void call_glDeleteProgramPipelines(GLsizei a0, const void * a1) { if (!g_gl_functions[187]) { report_missing_gl_function(187); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[187])(a0, a1); }
static MAC void call_glDeleteProgramsARB(GLsizei a0, const void * a1) { if (!g_gl_functions[188]) { report_missing_gl_function(188); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[188])(a0, a1); }
static MAC void call_glDeleteQueries(GLsizei a0, const void * a1) { if (!g_gl_functions[189]) { report_missing_gl_function(189); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[189])(a0, a1); }
static MAC void call_glDeleteQueriesARB(GLsizei a0, const void * a1) { if (!g_gl_functions[190]) { report_missing_gl_function(190); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[190])(a0, a1); }
static MAC void call_glDeleteRenderbuffers(GLsizei a0, const void * a1) { if (!g_gl_functions[191]) { report_missing_gl_function(191); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[191])(a0, a1); }
static MAC void call_glDeleteRenderbuffersEXT(GLsizei a0, const void * a1) { if (!g_gl_functions[192]) { report_missing_gl_function(192); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[192])(a0, a1); }
static MAC void call_glDeleteSamplers(GLsizei a0, const void * a1) { if (!g_gl_functions[193]) { report_missing_gl_function(193); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[193])(a0, a1); }
static MAC void call_glDeleteShader(GLuint a0) { if (!g_gl_functions[194]) { report_missing_gl_function(194); return; } ((void (WINAPI *)(GLuint))g_gl_functions[194])(a0); }
static MAC void call_glDeleteSync(GLsync a0) { if (!g_gl_functions[195]) { report_missing_gl_function(195); return; } ((void (WINAPI *)(GLsync))g_gl_functions[195])(a0); }
static MAC void call_glDeleteTextures(GLsizei a0, const void * a1) { if (!g_gl_functions[196]) { report_missing_gl_function(196); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[196])(a0, a1); }
static MAC void call_glDeleteTransformFeedbacks(GLsizei a0, const void * a1) { if (!g_gl_functions[197]) { report_missing_gl_function(197); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[197])(a0, a1); }
static MAC void call_glDeleteVertexArrays(GLsizei a0, const void * a1) { if (!g_gl_functions[198]) { report_missing_gl_function(198); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[198])(a0, a1); }
static MAC void call_glDeleteVertexArraysAPPLE(GLsizei a0, const void * a1) { if (!g_gl_functions[199]) { report_missing_gl_function(199); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[199])(a0, a1); }
static MAC void call_glDepthBoundsEXT(GLclampd a0, GLclampd a1) { if (!g_gl_functions[200]) { report_missing_gl_function(200); return; } ((void (WINAPI *)(GLclampd, GLclampd))g_gl_functions[200])(a0, a1); }
static MAC void call_glDepthFunc(GLenum a0) { if (!g_gl_functions[201]) { report_missing_gl_function(201); return; } ((void (WINAPI *)(GLenum))g_gl_functions[201])(a0); }
static MAC void call_glDepthMask(GLboolean a0) { if (!g_gl_functions[202]) { report_missing_gl_function(202); return; } ((void (WINAPI *)(GLboolean))g_gl_functions[202])(a0); }
static MAC void call_glDepthRange(GLclampd a0, GLclampd a1) { if (!g_gl_functions[203]) { report_missing_gl_function(203); return; } ((void (WINAPI *)(GLclampd, GLclampd))g_gl_functions[203])(a0, a1); }
static MAC void call_glDepthRangeArrayv(GLuint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[204]) { report_missing_gl_function(204); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *))g_gl_functions[204])(a0, a1, a2); }
static MAC void call_glDepthRangeIndexed(GLuint a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[205]) { report_missing_gl_function(205); return; } ((void (WINAPI *)(GLuint, GLdouble, GLdouble))g_gl_functions[205])(a0, a1, a2); }
static MAC void call_glDepthRangef(GLfloat a0, GLfloat a1) { if (!g_gl_functions[206]) { report_missing_gl_function(206); return; } ((void (WINAPI *)(GLfloat, GLfloat))g_gl_functions[206])(a0, a1); }
static MAC void call_glDetachObjectARB(GLhandleARB a0, GLhandleARB a1) { if (!g_gl_functions[207]) { report_missing_gl_function(207); return; } ((void (WINAPI *)(GLhandleARB, GLhandleARB))g_gl_functions[207])(a0, a1); }
static MAC void call_glDetachShader(GLuint a0, GLuint a1) { if (!g_gl_functions[208]) { report_missing_gl_function(208); return; } ((void (WINAPI *)(GLuint, GLuint))g_gl_functions[208])(a0, a1); }
static MAC void call_glDisable(GLenum a0) { if (!g_gl_functions[209]) { report_missing_gl_function(209); return; } ((void (WINAPI *)(GLenum))g_gl_functions[209])(a0); }
static MAC void call_glDisableClientState(GLenum a0) { if (!g_gl_functions[210]) { report_missing_gl_function(210); return; } ((void (WINAPI *)(GLenum))g_gl_functions[210])(a0); }
static MAC void call_glDisableIndexedEXT(GLenum a0, GLuint a1) { if (!g_gl_functions[211]) { report_missing_gl_function(211); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[211])(a0, a1); }
static MAC void call_glDisableVertexAttribAPPLE(GLuint a0, GLenum a1) { if (!g_gl_functions[212]) { report_missing_gl_function(212); return; } ((void (WINAPI *)(GLuint, GLenum))g_gl_functions[212])(a0, a1); }
static MAC void call_glDisableVertexAttribArray(GLuint a0) { if (!g_gl_functions[213]) { report_missing_gl_function(213); return; } ((void (WINAPI *)(GLuint))g_gl_functions[213])(a0); }
static MAC void call_glDisableVertexAttribArrayARB(GLuint a0) { if (!g_gl_functions[214]) { report_missing_gl_function(214); return; } ((void (WINAPI *)(GLuint))g_gl_functions[214])(a0); }
static MAC void call_glDisablei(GLenum a0, GLuint a1) { if (!g_gl_functions[215]) { report_missing_gl_function(215); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[215])(a0, a1); }
static MAC void call_glDrawArrays(GLenum a0, GLint a1, GLsizei a2) { if (!g_gl_functions[216]) { report_missing_gl_function(216); return; } ((void (WINAPI *)(GLenum, GLint, GLsizei))g_gl_functions[216])(a0, a1, a2); }
static MAC void call_glDrawArraysIndirect(GLenum a0, const void * a1) { if (!g_gl_functions[217]) { report_missing_gl_function(217); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[217])(a0, a1); }
static MAC void call_glDrawArraysInstanced(GLenum a0, GLint a1, GLsizei a2, GLsizei a3) { if (!g_gl_functions[218]) { report_missing_gl_function(218); return; } ((void (WINAPI *)(GLenum, GLint, GLsizei, GLsizei))g_gl_functions[218])(a0, a1, a2, a3); }
static MAC void call_glDrawArraysInstancedARB(GLenum a0, GLint a1, GLsizei a2, GLsizei a3) { if (!g_gl_functions[219]) { report_missing_gl_function(219); return; } ((void (WINAPI *)(GLenum, GLint, GLsizei, GLsizei))g_gl_functions[219])(a0, a1, a2, a3); }
static MAC void call_glDrawBuffer(GLenum a0) { if (!g_gl_functions[220]) { report_missing_gl_function(220); return; } ((void (WINAPI *)(GLenum))g_gl_functions[220])(a0); }
static MAC void call_glDrawBuffers(GLsizei a0, const void * a1) { if (!g_gl_functions[221]) { report_missing_gl_function(221); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[221])(a0, a1); }
static MAC void call_glDrawBuffersARB(GLsizei a0, const void * a1) { if (!g_gl_functions[222]) { report_missing_gl_function(222); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[222])(a0, a1); }
static MAC void call_glDrawElementArrayAPPLE(GLenum a0, GLint a1, GLsizei a2) { if (!g_gl_functions[223]) { report_missing_gl_function(223); return; } ((void (WINAPI *)(GLenum, GLint, GLsizei))g_gl_functions[223])(a0, a1, a2); }
static MAC void call_glDrawElements(GLenum a0, GLsizei a1, GLenum a2, const void * a3) { if (!g_gl_functions[224]) { report_missing_gl_function(224); return; } ((void (WINAPI *)(GLenum, GLsizei, GLenum, const void *))g_gl_functions[224])(a0, a1, a2, a3); }
static MAC void call_glDrawElementsBaseVertex(GLenum a0, GLsizei a1, GLenum a2, const void * a3, GLint a4) { if (!g_gl_functions[225]) { report_missing_gl_function(225); return; } ((void (WINAPI *)(GLenum, GLsizei, GLenum, const void *, GLint))g_gl_functions[225])(a0, a1, a2, a3, a4); }
static MAC void call_glDrawElementsIndirect(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[226]) { report_missing_gl_function(226); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[226])(a0, a1, a2); }
static MAC void call_glDrawElementsInstanced(GLenum a0, GLsizei a1, GLenum a2, const void * a3, GLsizei a4) { if (!g_gl_functions[227]) { report_missing_gl_function(227); return; } ((void (WINAPI *)(GLenum, GLsizei, GLenum, const void *, GLsizei))g_gl_functions[227])(a0, a1, a2, a3, a4); }
static MAC void call_glDrawElementsInstancedARB(GLenum a0, GLsizei a1, GLenum a2, const void * a3, GLsizei a4) { if (!g_gl_functions[228]) { report_missing_gl_function(228); return; } ((void (WINAPI *)(GLenum, GLsizei, GLenum, const void *, GLsizei))g_gl_functions[228])(a0, a1, a2, a3, a4); }
static MAC void call_glDrawElementsInstancedBaseVertex(GLenum a0, GLsizei a1, GLenum a2, const void * a3, GLsizei a4, GLint a5) { if (!g_gl_functions[229]) { report_missing_gl_function(229); return; } ((void (WINAPI *)(GLenum, GLsizei, GLenum, const void *, GLsizei, GLint))g_gl_functions[229])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glDrawPixels(GLsizei a0, GLsizei a1, GLenum a2, GLenum a3, const void * a4) { if (!g_gl_functions[230]) { report_missing_gl_function(230); return; } ((void (WINAPI *)(GLsizei, GLsizei, GLenum, GLenum, const void *))g_gl_functions[230])(a0, a1, a2, a3, a4); }
static MAC void call_glDrawRangeElementArrayAPPLE(GLenum a0, GLuint a1, GLuint a2, GLint a3, GLsizei a4) { if (!g_gl_functions[231]) { report_missing_gl_function(231); return; } ((void (WINAPI *)(GLenum, GLuint, GLuint, GLint, GLsizei))g_gl_functions[231])(a0, a1, a2, a3, a4); }
static MAC void call_glDrawRangeElements(GLenum a0, GLuint a1, GLuint a2, GLsizei a3, GLenum a4, const void * a5) { if (!g_gl_functions[232]) { report_missing_gl_function(232); return; } ((void (WINAPI *)(GLenum, GLuint, GLuint, GLsizei, GLenum, const void *))g_gl_functions[232])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glDrawRangeElementsBaseVertex(GLenum a0, GLuint a1, GLuint a2, GLsizei a3, GLenum a4, const void * a5, GLint a6) { if (!g_gl_functions[233]) { report_missing_gl_function(233); return; } ((void (WINAPI *)(GLenum, GLuint, GLuint, GLsizei, GLenum, const void *, GLint))g_gl_functions[233])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glDrawRangeElementsEXT(GLenum a0, GLuint a1, GLuint a2, GLsizei a3, GLenum a4, const void * a5) { if (!g_gl_functions[234]) { report_missing_gl_function(234); return; } ((void (WINAPI *)(GLenum, GLuint, GLuint, GLsizei, GLenum, const void *))g_gl_functions[234])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glDrawTransformFeedback(GLenum a0, GLuint a1) { if (!g_gl_functions[235]) { report_missing_gl_function(235); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[235])(a0, a1); }
static MAC void call_glDrawTransformFeedbackStream(GLenum a0, GLuint a1, GLuint a2) { if (!g_gl_functions[236]) { report_missing_gl_function(236); return; } ((void (WINAPI *)(GLenum, GLuint, GLuint))g_gl_functions[236])(a0, a1, a2); }
static MAC void call_glEdgeFlag(GLboolean a0) { if (!g_gl_functions[237]) { report_missing_gl_function(237); return; } ((void (WINAPI *)(GLboolean))g_gl_functions[237])(a0); }
static MAC void call_glEdgeFlagPointer(GLsizei a0, const void * a1) { if (!g_gl_functions[238]) { report_missing_gl_function(238); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[238])(a0, a1); }
static MAC void call_glEdgeFlagv(const void * a0) { if (!g_gl_functions[239]) { report_missing_gl_function(239); return; } ((void (WINAPI *)(const void *))g_gl_functions[239])(a0); }
static MAC void call_glElementPointerAPPLE(GLenum a0, const void * a1) { if (!g_gl_functions[240]) { report_missing_gl_function(240); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[240])(a0, a1); }
static MAC void call_glEnable(GLenum a0) { if (!g_gl_functions[241]) { report_missing_gl_function(241); return; } ((void (WINAPI *)(GLenum))g_gl_functions[241])(a0); }
static MAC void call_glEnableClientState(GLenum a0) { if (!g_gl_functions[242]) { report_missing_gl_function(242); return; } ((void (WINAPI *)(GLenum))g_gl_functions[242])(a0); }
static MAC void call_glEnableIndexedEXT(GLenum a0, GLuint a1) { if (!g_gl_functions[243]) { report_missing_gl_function(243); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[243])(a0, a1); }
static MAC void call_glEnableVertexAttribAPPLE(GLuint a0, GLenum a1) { if (!g_gl_functions[244]) { report_missing_gl_function(244); return; } ((void (WINAPI *)(GLuint, GLenum))g_gl_functions[244])(a0, a1); }
static MAC void call_glEnableVertexAttribArray(GLuint a0) { if (!g_gl_functions[245]) { report_missing_gl_function(245); return; } ((void (WINAPI *)(GLuint))g_gl_functions[245])(a0); }
static MAC void call_glEnableVertexAttribArrayARB(GLuint a0) { if (!g_gl_functions[246]) { report_missing_gl_function(246); return; } ((void (WINAPI *)(GLuint))g_gl_functions[246])(a0); }
static MAC void call_glEnablei(GLenum a0, GLuint a1) { if (!g_gl_functions[247]) { report_missing_gl_function(247); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[247])(a0, a1); }
static MAC void call_glEnd(void) { if (!g_gl_functions[248]) { report_missing_gl_function(248); return; } ((void (WINAPI *)(void))g_gl_functions[248])(); }
static MAC void call_glEndConditionalRender(void) { if (!g_gl_functions[249]) { report_missing_gl_function(249); return; } ((void (WINAPI *)(void))g_gl_functions[249])(); }
static MAC void call_glEndConditionalRenderNV(void) { if (!g_gl_functions[250]) { report_missing_gl_function(250); return; } ((void (WINAPI *)(void))g_gl_functions[250])(); }
static MAC void call_glEndList(void) { if (!g_gl_functions[251]) { report_missing_gl_function(251); return; } ((void (WINAPI *)(void))g_gl_functions[251])(); }
static MAC void call_glEndQuery(GLenum a0) { if (!g_gl_functions[252]) { report_missing_gl_function(252); return; } ((void (WINAPI *)(GLenum))g_gl_functions[252])(a0); }
static MAC void call_glEndQueryARB(GLenum a0) { if (!g_gl_functions[253]) { report_missing_gl_function(253); return; } ((void (WINAPI *)(GLenum))g_gl_functions[253])(a0); }
static MAC void call_glEndQueryIndexed(GLenum a0, GLuint a1) { if (!g_gl_functions[254]) { report_missing_gl_function(254); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[254])(a0, a1); }
static MAC void call_glEndTransformFeedback(void) { if (!g_gl_functions[255]) { report_missing_gl_function(255); return; } ((void (WINAPI *)(void))g_gl_functions[255])(); }
static MAC void call_glEndTransformFeedbackEXT(void) { if (!g_gl_functions[256]) { report_missing_gl_function(256); return; } ((void (WINAPI *)(void))g_gl_functions[256])(); }
static MAC void call_glEvalCoord1d(GLdouble a0) { if (!g_gl_functions[257]) { report_missing_gl_function(257); return; } ((void (WINAPI *)(GLdouble))g_gl_functions[257])(a0); }
static MAC void call_glEvalCoord1dv(const void * a0) { if (!g_gl_functions[258]) { report_missing_gl_function(258); return; } ((void (WINAPI *)(const void *))g_gl_functions[258])(a0); }
static MAC void call_glEvalCoord1f(GLfloat a0) { if (!g_gl_functions[259]) { report_missing_gl_function(259); return; } ((void (WINAPI *)(GLfloat))g_gl_functions[259])(a0); }
static MAC void call_glEvalCoord1fv(const void * a0) { if (!g_gl_functions[260]) { report_missing_gl_function(260); return; } ((void (WINAPI *)(const void *))g_gl_functions[260])(a0); }
static MAC void call_glEvalCoord2d(GLdouble a0, GLdouble a1) { if (!g_gl_functions[261]) { report_missing_gl_function(261); return; } ((void (WINAPI *)(GLdouble, GLdouble))g_gl_functions[261])(a0, a1); }
static MAC void call_glEvalCoord2dv(const void * a0) { if (!g_gl_functions[262]) { report_missing_gl_function(262); return; } ((void (WINAPI *)(const void *))g_gl_functions[262])(a0); }
static MAC void call_glEvalCoord2f(GLfloat a0, GLfloat a1) { if (!g_gl_functions[263]) { report_missing_gl_function(263); return; } ((void (WINAPI *)(GLfloat, GLfloat))g_gl_functions[263])(a0, a1); }
static MAC void call_glEvalCoord2fv(const void * a0) { if (!g_gl_functions[264]) { report_missing_gl_function(264); return; } ((void (WINAPI *)(const void *))g_gl_functions[264])(a0); }
static MAC void call_glEvalMesh1(GLenum a0, GLint a1, GLint a2) { if (!g_gl_functions[265]) { report_missing_gl_function(265); return; } ((void (WINAPI *)(GLenum, GLint, GLint))g_gl_functions[265])(a0, a1, a2); }
static MAC void call_glEvalMesh2(GLenum a0, GLint a1, GLint a2, GLint a3, GLint a4) { if (!g_gl_functions[266]) { report_missing_gl_function(266); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLint, GLint))g_gl_functions[266])(a0, a1, a2, a3, a4); }
static MAC void call_glEvalPoint1(GLint a0) { if (!g_gl_functions[267]) { report_missing_gl_function(267); return; } ((void (WINAPI *)(GLint))g_gl_functions[267])(a0); }
static MAC void call_glEvalPoint2(GLint a0, GLint a1) { if (!g_gl_functions[268]) { report_missing_gl_function(268); return; } ((void (WINAPI *)(GLint, GLint))g_gl_functions[268])(a0, a1); }
static MAC void call_glFeedbackBuffer(GLsizei a0, GLenum a1, const void * a2) { if (!g_gl_functions[269]) { report_missing_gl_function(269); return; } ((void (WINAPI *)(GLsizei, GLenum, const void *))g_gl_functions[269])(a0, a1, a2); }
static MAC GLsync call_glFenceSync(GLenum a0, GLbitfield a1) { if (!g_gl_functions[270]) { report_missing_gl_function(270); return 0; } return ((GLsync (WINAPI *)(GLenum, GLbitfield))g_gl_functions[270])(a0, a1); }
static MAC void call_glFinalCombinerInputNV(GLenum a0, GLenum a1, GLenum a2, GLenum a3) { if (!g_gl_functions[271]) { report_missing_gl_function(271); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLenum))g_gl_functions[271])(a0, a1, a2, a3); }
static MAC void call_glFinish(void) { if (!g_gl_functions[272]) { report_missing_gl_function(272); return; } ((void (WINAPI *)(void))g_gl_functions[272])(); }
static MAC void call_glFinishFenceAPPLE(GLuint a0) { if (!g_gl_functions[273]) { report_missing_gl_function(273); return; } ((void (WINAPI *)(GLuint))g_gl_functions[273])(a0); }
static MAC void call_glFinishObjectAPPLE(GLenum a0, GLint a1) { if (!g_gl_functions[274]) { report_missing_gl_function(274); return; } ((void (WINAPI *)(GLenum, GLint))g_gl_functions[274])(a0, a1); }
static MAC void call_glFlush(void) { if (!g_gl_functions[275]) { report_missing_gl_function(275); return; } ((void (WINAPI *)(void))g_gl_functions[275])(); }
static MAC void call_glFlushMappedBufferRange(GLenum a0, GLintptr a1, GLsizeiptr a2) { if (!g_gl_functions[276]) { report_missing_gl_function(276); return; } ((void (WINAPI *)(GLenum, GLintptr, GLsizeiptr))g_gl_functions[276])(a0, a1, a2); }
static MAC void call_glFlushMappedBufferRangeAPPLE(GLenum a0, GLintptr a1, GLsizeiptr a2) { if (!g_gl_functions[277]) { report_missing_gl_function(277); return; } ((void (WINAPI *)(GLenum, GLintptr, GLsizeiptr))g_gl_functions[277])(a0, a1, a2); }
static MAC void call_glFlushVertexArrayRangeAPPLE(GLsizei a0, const void * a1) { if (!g_gl_functions[278]) { report_missing_gl_function(278); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[278])(a0, a1); }
static MAC void call_glFogCoordPointer(GLenum a0, GLsizei a1, const void * a2) { if (!g_gl_functions[279]) { report_missing_gl_function(279); return; } ((void (WINAPI *)(GLenum, GLsizei, const void *))g_gl_functions[279])(a0, a1, a2); }
static MAC void call_glFogCoordPointerEXT(GLenum a0, GLsizei a1, const void * a2) { if (!g_gl_functions[280]) { report_missing_gl_function(280); return; } ((void (WINAPI *)(GLenum, GLsizei, const void *))g_gl_functions[280])(a0, a1, a2); }
static MAC void call_glFogCoordd(GLdouble a0) { if (!g_gl_functions[281]) { report_missing_gl_function(281); return; } ((void (WINAPI *)(GLdouble))g_gl_functions[281])(a0); }
static MAC void call_glFogCoorddEXT(GLdouble a0) { if (!g_gl_functions[282]) { report_missing_gl_function(282); return; } ((void (WINAPI *)(GLdouble))g_gl_functions[282])(a0); }
static MAC void call_glFogCoorddv(const void * a0) { if (!g_gl_functions[283]) { report_missing_gl_function(283); return; } ((void (WINAPI *)(const void *))g_gl_functions[283])(a0); }
static MAC void call_glFogCoorddvEXT(const void * a0) { if (!g_gl_functions[284]) { report_missing_gl_function(284); return; } ((void (WINAPI *)(const void *))g_gl_functions[284])(a0); }
static MAC void call_glFogCoordf(GLfloat a0) { if (!g_gl_functions[285]) { report_missing_gl_function(285); return; } ((void (WINAPI *)(GLfloat))g_gl_functions[285])(a0); }
static MAC void call_glFogCoordfEXT(GLfloat a0) { if (!g_gl_functions[286]) { report_missing_gl_function(286); return; } ((void (WINAPI *)(GLfloat))g_gl_functions[286])(a0); }
static MAC void call_glFogCoordfv(const void * a0) { if (!g_gl_functions[287]) { report_missing_gl_function(287); return; } ((void (WINAPI *)(const void *))g_gl_functions[287])(a0); }
static MAC void call_glFogCoordfvEXT(const void * a0) { if (!g_gl_functions[288]) { report_missing_gl_function(288); return; } ((void (WINAPI *)(const void *))g_gl_functions[288])(a0); }
static MAC void call_glFogf(GLenum a0, GLfloat a1) { if (!g_gl_functions[289]) { report_missing_gl_function(289); return; } ((void (WINAPI *)(GLenum, GLfloat))g_gl_functions[289])(a0, a1); }
static MAC void call_glFogfv(GLenum a0, const void * a1) { if (!g_gl_functions[290]) { report_missing_gl_function(290); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[290])(a0, a1); }
static MAC void call_glFogi(GLenum a0, GLint a1) { if (!g_gl_functions[291]) { report_missing_gl_function(291); return; } ((void (WINAPI *)(GLenum, GLint))g_gl_functions[291])(a0, a1); }
static MAC void call_glFogiv(GLenum a0, const void * a1) { if (!g_gl_functions[292]) { report_missing_gl_function(292); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[292])(a0, a1); }
static MAC void call_glFramebufferRenderbuffer(GLenum a0, GLenum a1, GLenum a2, GLuint a3) { if (!g_gl_functions[293]) { report_missing_gl_function(293); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLuint))g_gl_functions[293])(a0, a1, a2, a3); }
static MAC void call_glFramebufferRenderbufferEXT(GLenum a0, GLenum a1, GLenum a2, GLuint a3) { if (!g_gl_functions[294]) { report_missing_gl_function(294); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLuint))g_gl_functions[294])(a0, a1, a2, a3); }
static MAC void call_glFramebufferTexture(GLenum a0, GLenum a1, GLuint a2, GLint a3) { if (!g_gl_functions[295]) { report_missing_gl_function(295); return; } ((void (WINAPI *)(GLenum, GLenum, GLuint, GLint))g_gl_functions[295])(a0, a1, a2, a3); }
static MAC void call_glFramebufferTexture1D(GLenum a0, GLenum a1, GLenum a2, GLuint a3, GLint a4) { if (!g_gl_functions[296]) { report_missing_gl_function(296); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLuint, GLint))g_gl_functions[296])(a0, a1, a2, a3, a4); }
static MAC void call_glFramebufferTexture1DEXT(GLenum a0, GLenum a1, GLenum a2, GLuint a3, GLint a4) { if (!g_gl_functions[297]) { report_missing_gl_function(297); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLuint, GLint))g_gl_functions[297])(a0, a1, a2, a3, a4); }
static MAC void call_glFramebufferTexture2D(GLenum a0, GLenum a1, GLenum a2, GLuint a3, GLint a4) { if (!g_gl_functions[298]) { report_missing_gl_function(298); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLuint, GLint))g_gl_functions[298])(a0, a1, a2, a3, a4); }
static MAC void call_glFramebufferTexture2DEXT(GLenum a0, GLenum a1, GLenum a2, GLuint a3, GLint a4) { if (!g_gl_functions[299]) { report_missing_gl_function(299); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLuint, GLint))g_gl_functions[299])(a0, a1, a2, a3, a4); }
static MAC void call_glFramebufferTexture3D(GLenum a0, GLenum a1, GLenum a2, GLuint a3, GLint a4, GLint a5) { if (!g_gl_functions[300]) { report_missing_gl_function(300); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLuint, GLint, GLint))g_gl_functions[300])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glFramebufferTexture3DEXT(GLenum a0, GLenum a1, GLenum a2, GLuint a3, GLint a4, GLint a5) { if (!g_gl_functions[301]) { report_missing_gl_function(301); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLuint, GLint, GLint))g_gl_functions[301])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glFramebufferTextureEXT(GLenum a0, GLenum a1, GLuint a2, GLint a3) { if (!g_gl_functions[302]) { report_missing_gl_function(302); return; } ((void (WINAPI *)(GLenum, GLenum, GLuint, GLint))g_gl_functions[302])(a0, a1, a2, a3); }
static MAC void call_glFramebufferTextureFaceEXT(GLenum a0, GLenum a1, GLuint a2, GLint a3, GLenum a4) { if (!g_gl_functions[303]) { report_missing_gl_function(303); return; } ((void (WINAPI *)(GLenum, GLenum, GLuint, GLint, GLenum))g_gl_functions[303])(a0, a1, a2, a3, a4); }
static MAC void call_glFramebufferTextureLayer(GLenum a0, GLenum a1, GLuint a2, GLint a3, GLint a4) { if (!g_gl_functions[304]) { report_missing_gl_function(304); return; } ((void (WINAPI *)(GLenum, GLenum, GLuint, GLint, GLint))g_gl_functions[304])(a0, a1, a2, a3, a4); }
static MAC void call_glFramebufferTextureLayerEXT(GLenum a0, GLenum a1, GLuint a2, GLint a3, GLint a4) { if (!g_gl_functions[305]) { report_missing_gl_function(305); return; } ((void (WINAPI *)(GLenum, GLenum, GLuint, GLint, GLint))g_gl_functions[305])(a0, a1, a2, a3, a4); }
static MAC void call_glFrontFace(GLenum a0) { if (!g_gl_functions[306]) { report_missing_gl_function(306); return; } ((void (WINAPI *)(GLenum))g_gl_functions[306])(a0); }
static MAC void call_glFrustum(GLdouble a0, GLdouble a1, GLdouble a2, GLdouble a3, GLdouble a4, GLdouble a5) { if (!g_gl_functions[307]) { report_missing_gl_function(307); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[307])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glGenBuffers(GLsizei a0, const void * a1) { if (!g_gl_functions[308]) { report_missing_gl_function(308); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[308])(a0, a1); }
static MAC void call_glGenBuffersARB(GLsizei a0, const void * a1) { if (!g_gl_functions[309]) { report_missing_gl_function(309); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[309])(a0, a1); }
static MAC void call_glGenFencesAPPLE(GLsizei a0, const void * a1) { if (!g_gl_functions[310]) { report_missing_gl_function(310); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[310])(a0, a1); }
static MAC void call_glGenFramebuffers(GLsizei a0, const void * a1) { if (!g_gl_functions[311]) { report_missing_gl_function(311); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[311])(a0, a1); }
static MAC void call_glGenFramebuffersEXT(GLsizei a0, const void * a1) { if (!g_gl_functions[312]) { report_missing_gl_function(312); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[312])(a0, a1); }
static MAC GLuint call_glGenLists(GLsizei a0) { if (!g_gl_functions[313]) { report_missing_gl_function(313); return 0; } return ((GLuint (WINAPI *)(GLsizei))g_gl_functions[313])(a0); }
static MAC void call_glGenProgramPipelines(GLsizei a0, const void * a1) { if (!g_gl_functions[314]) { report_missing_gl_function(314); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[314])(a0, a1); }
static MAC void call_glGenProgramsARB(GLsizei a0, const void * a1) { if (!g_gl_functions[315]) { report_missing_gl_function(315); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[315])(a0, a1); }
static MAC void call_glGenQueries(GLsizei a0, const void * a1) { if (!g_gl_functions[316]) { report_missing_gl_function(316); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[316])(a0, a1); }
static MAC void call_glGenQueriesARB(GLsizei a0, const void * a1) { if (!g_gl_functions[317]) { report_missing_gl_function(317); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[317])(a0, a1); }
static MAC void call_glGenRenderbuffers(GLsizei a0, const void * a1) { if (!g_gl_functions[318]) { report_missing_gl_function(318); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[318])(a0, a1); }
static MAC void call_glGenRenderbuffersEXT(GLsizei a0, const void * a1) { if (!g_gl_functions[319]) { report_missing_gl_function(319); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[319])(a0, a1); }
static MAC void call_glGenSamplers(GLsizei a0, const void * a1) { if (!g_gl_functions[320]) { report_missing_gl_function(320); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[320])(a0, a1); }
static MAC void call_glGenTextures(GLsizei a0, const void * a1) { if (!g_gl_functions[321]) { report_missing_gl_function(321); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[321])(a0, a1); }
static MAC void call_glGenTransformFeedbacks(GLsizei a0, const void * a1) { if (!g_gl_functions[322]) { report_missing_gl_function(322); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[322])(a0, a1); }
static MAC void call_glGenVertexArrays(GLsizei a0, const void * a1) { if (!g_gl_functions[323]) { report_missing_gl_function(323); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[323])(a0, a1); }
static MAC void call_glGenVertexArraysAPPLE(GLsizei a0, const void * a1) { if (!g_gl_functions[324]) { report_missing_gl_function(324); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[324])(a0, a1); }
static MAC void call_glGenerateMipmap(GLenum a0) { if (!g_gl_functions[325]) { report_missing_gl_function(325); return; } ((void (WINAPI *)(GLenum))g_gl_functions[325])(a0); }
static MAC void call_glGenerateMipmapEXT(GLenum a0) { if (!g_gl_functions[326]) { report_missing_gl_function(326); return; } ((void (WINAPI *)(GLenum))g_gl_functions[326])(a0); }
static MAC void call_glGetActiveAttrib(GLuint a0, GLuint a1, GLsizei a2, const void * a3, const void * a4, const void * a5, const void * a6) { if (!g_gl_functions[327]) { report_missing_gl_function(327); return; } ((void (WINAPI *)(GLuint, GLuint, GLsizei, const void *, const void *, const void *, const void *))g_gl_functions[327])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glGetActiveAttribARB(GLhandleARB a0, GLuint a1, GLsizei a2, const void * a3, const void * a4, const void * a5, const void * a6) { if (!g_gl_functions[328]) { report_missing_gl_function(328); return; } ((void (WINAPI *)(GLhandleARB, GLuint, GLsizei, const void *, const void *, const void *, const void *))g_gl_functions[328])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glGetActiveSubroutineName(GLuint a0, GLenum a1, GLuint a2, GLsizei a3, const void * a4, const void * a5) { if (!g_gl_functions[329]) { report_missing_gl_function(329); return; } ((void (WINAPI *)(GLuint, GLenum, GLuint, GLsizei, const void *, const void *))g_gl_functions[329])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glGetActiveSubroutineUniformName(GLuint a0, GLenum a1, GLuint a2, GLsizei a3, const void * a4, const void * a5) { if (!g_gl_functions[330]) { report_missing_gl_function(330); return; } ((void (WINAPI *)(GLuint, GLenum, GLuint, GLsizei, const void *, const void *))g_gl_functions[330])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glGetActiveSubroutineUniformiv(GLuint a0, GLenum a1, GLuint a2, GLenum a3, const void * a4) { if (!g_gl_functions[331]) { report_missing_gl_function(331); return; } ((void (WINAPI *)(GLuint, GLenum, GLuint, GLenum, const void *))g_gl_functions[331])(a0, a1, a2, a3, a4); }
static MAC void call_glGetActiveUniform(GLuint a0, GLuint a1, GLsizei a2, const void * a3, const void * a4, const void * a5, const void * a6) { if (!g_gl_functions[332]) { report_missing_gl_function(332); return; } ((void (WINAPI *)(GLuint, GLuint, GLsizei, const void *, const void *, const void *, const void *))g_gl_functions[332])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glGetActiveUniformARB(GLhandleARB a0, GLuint a1, GLsizei a2, const void * a3, const void * a4, const void * a5, const void * a6) { if (!g_gl_functions[333]) { report_missing_gl_function(333); return; } ((void (WINAPI *)(GLhandleARB, GLuint, GLsizei, const void *, const void *, const void *, const void *))g_gl_functions[333])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glGetActiveUniformBlockName(GLuint a0, GLuint a1, GLsizei a2, const void * a3, const void * a4) { if (!g_gl_functions[334]) { report_missing_gl_function(334); return; } ((void (WINAPI *)(GLuint, GLuint, GLsizei, const void *, const void *))g_gl_functions[334])(a0, a1, a2, a3, a4); }
static MAC void call_glGetActiveUniformBlockiv(GLuint a0, GLuint a1, GLenum a2, const void * a3) { if (!g_gl_functions[335]) { report_missing_gl_function(335); return; } ((void (WINAPI *)(GLuint, GLuint, GLenum, const void *))g_gl_functions[335])(a0, a1, a2, a3); }
static MAC void call_glGetActiveUniformName(GLuint a0, GLuint a1, GLsizei a2, const void * a3, const void * a4) { if (!g_gl_functions[336]) { report_missing_gl_function(336); return; } ((void (WINAPI *)(GLuint, GLuint, GLsizei, const void *, const void *))g_gl_functions[336])(a0, a1, a2, a3, a4); }
static MAC void call_glGetActiveUniformsiv(GLuint a0, GLsizei a1, const void * a2, GLenum a3, const void * a4) { if (!g_gl_functions[337]) { report_missing_gl_function(337); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *, GLenum, const void *))g_gl_functions[337])(a0, a1, a2, a3, a4); }
static MAC void call_glGetAttachedObjectsARB(GLhandleARB a0, GLsizei a1, const void * a2, const void * a3) { if (!g_gl_functions[338]) { report_missing_gl_function(338); return; } ((void (WINAPI *)(GLhandleARB, GLsizei, const void *, const void *))g_gl_functions[338])(a0, a1, a2, a3); }
static MAC void call_glGetAttachedShaders(GLuint a0, GLsizei a1, const void * a2, const void * a3) { if (!g_gl_functions[339]) { report_missing_gl_function(339); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *, const void *))g_gl_functions[339])(a0, a1, a2, a3); }
static MAC GLint call_glGetAttribLocation(GLuint a0, const void * a1) { if (!g_gl_functions[340]) { report_missing_gl_function(340); return 0; } return ((GLint (WINAPI *)(GLuint, const void *))g_gl_functions[340])(a0, a1); }
static MAC GLint call_glGetAttribLocationARB(GLhandleARB a0, const void * a1) { if (!g_gl_functions[341]) { report_missing_gl_function(341); return 0; } return ((GLint (WINAPI *)(GLhandleARB, const void *))g_gl_functions[341])(a0, a1); }
static MAC void call_glGetBooleanIndexedvEXT(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[342]) { report_missing_gl_function(342); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[342])(a0, a1, a2); }
static MAC void call_glGetBooleani_v(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[343]) { report_missing_gl_function(343); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[343])(a0, a1, a2); }
static MAC void call_glGetBooleanv(GLenum a0, const void * a1) { if (!g_gl_functions[344]) { report_missing_gl_function(344); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[344])(a0, a1); }
static MAC void call_glGetBufferParameteri64v(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[345]) { report_missing_gl_function(345); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[345])(a0, a1, a2); }
static MAC void call_glGetBufferParameteriv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[346]) { report_missing_gl_function(346); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[346])(a0, a1, a2); }
static MAC void call_glGetBufferParameterivARB(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[347]) { report_missing_gl_function(347); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[347])(a0, a1, a2); }
static MAC void call_glGetBufferPointerv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[348]) { report_missing_gl_function(348); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[348])(a0, a1, a2); }
static MAC void call_glGetBufferPointervARB(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[349]) { report_missing_gl_function(349); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[349])(a0, a1, a2); }
static MAC void call_glGetBufferSubData(GLenum a0, GLintptr a1, GLsizeiptr a2, const void * a3) { if (!g_gl_functions[350]) { report_missing_gl_function(350); return; } ((void (WINAPI *)(GLenum, GLintptr, GLsizeiptr, const void *))g_gl_functions[350])(a0, a1, a2, a3); }
static MAC void call_glGetBufferSubDataARB(GLenum a0, GLintptrARB a1, GLsizeiptrARB a2, const void * a3) { if (!g_gl_functions[351]) { report_missing_gl_function(351); return; } ((void (WINAPI *)(GLenum, GLintptrARB, GLsizeiptrARB, const void *))g_gl_functions[351])(a0, a1, a2, a3); }
static MAC void call_glGetClipPlane(GLenum a0, const void * a1) { if (!g_gl_functions[352]) { report_missing_gl_function(352); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[352])(a0, a1); }
static MAC void call_glGetColorTable(GLenum a0, GLenum a1, GLenum a2, const void * a3) { if (!g_gl_functions[353]) { report_missing_gl_function(353); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, const void *))g_gl_functions[353])(a0, a1, a2, a3); }
static MAC void call_glGetColorTableEXT(GLenum a0, GLenum a1, GLenum a2, const void * a3) { if (!g_gl_functions[354]) { report_missing_gl_function(354); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, const void *))g_gl_functions[354])(a0, a1, a2, a3); }
static MAC void call_glGetColorTableParameterfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[355]) { report_missing_gl_function(355); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[355])(a0, a1, a2); }
static MAC void call_glGetColorTableParameterfvEXT(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[356]) { report_missing_gl_function(356); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[356])(a0, a1, a2); }
static MAC void call_glGetColorTableParameteriv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[357]) { report_missing_gl_function(357); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[357])(a0, a1, a2); }
static MAC void call_glGetColorTableParameterivEXT(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[358]) { report_missing_gl_function(358); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[358])(a0, a1, a2); }
static MAC void call_glGetCombinerInputParameterfvNV(GLenum a0, GLenum a1, GLenum a2, GLenum a3, const void * a4) { if (!g_gl_functions[359]) { report_missing_gl_function(359); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLenum, const void *))g_gl_functions[359])(a0, a1, a2, a3, a4); }
static MAC void call_glGetCombinerInputParameterivNV(GLenum a0, GLenum a1, GLenum a2, GLenum a3, const void * a4) { if (!g_gl_functions[360]) { report_missing_gl_function(360); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLenum, const void *))g_gl_functions[360])(a0, a1, a2, a3, a4); }
static MAC void call_glGetCombinerOutputParameterfvNV(GLenum a0, GLenum a1, GLenum a2, const void * a3) { if (!g_gl_functions[361]) { report_missing_gl_function(361); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, const void *))g_gl_functions[361])(a0, a1, a2, a3); }
static MAC void call_glGetCombinerOutputParameterivNV(GLenum a0, GLenum a1, GLenum a2, const void * a3) { if (!g_gl_functions[362]) { report_missing_gl_function(362); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, const void *))g_gl_functions[362])(a0, a1, a2, a3); }
static MAC void call_glGetCombinerStageParameterfvNV(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[363]) { report_missing_gl_function(363); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[363])(a0, a1, a2); }
static MAC void call_glGetCompressedTexImage(GLenum a0, GLint a1, const void * a2) { if (!g_gl_functions[364]) { report_missing_gl_function(364); return; } ((void (WINAPI *)(GLenum, GLint, const void *))g_gl_functions[364])(a0, a1, a2); }
static MAC void call_glGetCompressedTexImageARB(GLenum a0, GLint a1, const void * a2) { if (!g_gl_functions[365]) { report_missing_gl_function(365); return; } ((void (WINAPI *)(GLenum, GLint, const void *))g_gl_functions[365])(a0, a1, a2); }
static MAC void call_glGetConvolutionFilter(GLenum a0, GLenum a1, GLenum a2, const void * a3) { if (!g_gl_functions[366]) { report_missing_gl_function(366); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, const void *))g_gl_functions[366])(a0, a1, a2, a3); }
static MAC void call_glGetConvolutionParameterfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[367]) { report_missing_gl_function(367); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[367])(a0, a1, a2); }
static MAC void call_glGetConvolutionParameteriv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[368]) { report_missing_gl_function(368); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[368])(a0, a1, a2); }
static MAC void call_glGetDoublei_v(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[369]) { report_missing_gl_function(369); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[369])(a0, a1, a2); }
static MAC void call_glGetDoublev(GLenum a0, const void * a1) { if (!g_gl_functions[370]) { report_missing_gl_function(370); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[370])(a0, a1); }
static MAC GLenum call_glGetError(void) { if (!g_gl_functions[371]) { report_missing_gl_function(371); return 0; } return ((GLenum (WINAPI *)(void))g_gl_functions[371])(); }
static MAC void call_glGetFinalCombinerInputParameterfvNV(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[372]) { report_missing_gl_function(372); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[372])(a0, a1, a2); }
static MAC void call_glGetFinalCombinerInputParameterivNV(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[373]) { report_missing_gl_function(373); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[373])(a0, a1, a2); }
static MAC void call_glGetFloati_v(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[374]) { report_missing_gl_function(374); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[374])(a0, a1, a2); }
static MAC void call_glGetFloatv(GLenum a0, const void * a1) { if (!g_gl_functions[375]) { report_missing_gl_function(375); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[375])(a0, a1); }
static MAC GLint call_glGetFragDataIndex(GLuint a0, const void * a1) { if (!g_gl_functions[376]) { report_missing_gl_function(376); return 0; } return ((GLint (WINAPI *)(GLuint, const void *))g_gl_functions[376])(a0, a1); }
static MAC GLint call_glGetFragDataLocation(GLuint a0, const void * a1) { if (!g_gl_functions[377]) { report_missing_gl_function(377); return 0; } return ((GLint (WINAPI *)(GLuint, const void *))g_gl_functions[377])(a0, a1); }
static MAC GLint call_glGetFragDataLocationEXT(GLuint a0, const void * a1) { if (!g_gl_functions[378]) { report_missing_gl_function(378); return 0; } return ((GLint (WINAPI *)(GLuint, const void *))g_gl_functions[378])(a0, a1); }
static MAC void call_glGetFramebufferAttachmentParameteriv(GLenum a0, GLenum a1, GLenum a2, const void * a3) { if (!g_gl_functions[379]) { report_missing_gl_function(379); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, const void *))g_gl_functions[379])(a0, a1, a2, a3); }
static MAC void call_glGetFramebufferAttachmentParameterivEXT(GLenum a0, GLenum a1, GLenum a2, const void * a3) { if (!g_gl_functions[380]) { report_missing_gl_function(380); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, const void *))g_gl_functions[380])(a0, a1, a2, a3); }
static MAC GLhandleARB call_glGetHandleARB(GLenum a0) { if (!g_gl_functions[381]) { report_missing_gl_function(381); return 0; } return ((GLhandleARB (WINAPI *)(GLenum))g_gl_functions[381])(a0); }
static MAC void call_glGetHistogram(GLenum a0, GLboolean a1, GLenum a2, GLenum a3, const void * a4) { if (!g_gl_functions[382]) { report_missing_gl_function(382); return; } ((void (WINAPI *)(GLenum, GLboolean, GLenum, GLenum, const void *))g_gl_functions[382])(a0, a1, a2, a3, a4); }
static MAC void call_glGetHistogramParameterfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[383]) { report_missing_gl_function(383); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[383])(a0, a1, a2); }
static MAC void call_glGetHistogramParameteriv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[384]) { report_missing_gl_function(384); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[384])(a0, a1, a2); }
static MAC void call_glGetInfoLogARB(GLhandleARB a0, GLsizei a1, const void * a2, const void * a3) { if (!g_gl_functions[385]) { report_missing_gl_function(385); return; } ((void (WINAPI *)(GLhandleARB, GLsizei, const void *, const void *))g_gl_functions[385])(a0, a1, a2, a3); }
static MAC void call_glGetInteger64i_v(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[386]) { report_missing_gl_function(386); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[386])(a0, a1, a2); }
static MAC void call_glGetInteger64v(GLenum a0, const void * a1) { if (!g_gl_functions[387]) { report_missing_gl_function(387); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[387])(a0, a1); }
static MAC void call_glGetIntegerIndexedvEXT(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[388]) { report_missing_gl_function(388); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[388])(a0, a1, a2); }
static MAC void call_glGetIntegeri_v(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[389]) { report_missing_gl_function(389); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[389])(a0, a1, a2); }
static MAC void call_glGetIntegerv(GLenum a0, const void * a1) { if (!g_gl_functions[390]) { report_missing_gl_function(390); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[390])(a0, a1); }
static MAC void call_glGetInternalformativ(GLenum a0, GLenum a1, GLenum a2, GLsizei a3, const void * a4) { if (!g_gl_functions[391]) { report_missing_gl_function(391); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLsizei, const void *))g_gl_functions[391])(a0, a1, a2, a3, a4); }
static MAC void call_glGetLightfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[392]) { report_missing_gl_function(392); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[392])(a0, a1, a2); }
static MAC void call_glGetLightiv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[393]) { report_missing_gl_function(393); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[393])(a0, a1, a2); }
static MAC void call_glGetMapdv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[394]) { report_missing_gl_function(394); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[394])(a0, a1, a2); }
static MAC void call_glGetMapfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[395]) { report_missing_gl_function(395); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[395])(a0, a1, a2); }
static MAC void call_glGetMapiv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[396]) { report_missing_gl_function(396); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[396])(a0, a1, a2); }
static MAC void call_glGetMaterialfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[397]) { report_missing_gl_function(397); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[397])(a0, a1, a2); }
static MAC void call_glGetMaterialiv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[398]) { report_missing_gl_function(398); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[398])(a0, a1, a2); }
static MAC void call_glGetMinmax(GLenum a0, GLboolean a1, GLenum a2, GLenum a3, const void * a4) { if (!g_gl_functions[399]) { report_missing_gl_function(399); return; } ((void (WINAPI *)(GLenum, GLboolean, GLenum, GLenum, const void *))g_gl_functions[399])(a0, a1, a2, a3, a4); }
static MAC void call_glGetMinmaxParameterfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[400]) { report_missing_gl_function(400); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[400])(a0, a1, a2); }
static MAC void call_glGetMinmaxParameteriv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[401]) { report_missing_gl_function(401); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[401])(a0, a1, a2); }
static MAC void call_glGetMultisamplefv(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[402]) { report_missing_gl_function(402); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[402])(a0, a1, a2); }
static MAC void call_glGetNamedStringARB(GLint a0, const void * a1, GLsizei a2, const void * a3, const void * a4) { if (!g_gl_functions[403]) { report_missing_gl_function(403); return; } ((void (WINAPI *)(GLint, const void *, GLsizei, const void *, const void *))g_gl_functions[403])(a0, a1, a2, a3, a4); }
static MAC void call_glGetNamedStringivARB(GLint a0, const void * a1, GLenum a2, const void * a3) { if (!g_gl_functions[404]) { report_missing_gl_function(404); return; } ((void (WINAPI *)(GLint, const void *, GLenum, const void *))g_gl_functions[404])(a0, a1, a2, a3); }
static MAC void call_glGetObjectLabelEXT(GLenum a0, GLuint a1, GLsizei a2, const void * a3, const void * a4) { if (!g_gl_functions[405]) { report_missing_gl_function(405); return; } ((void (WINAPI *)(GLenum, GLuint, GLsizei, const void *, const void *))g_gl_functions[405])(a0, a1, a2, a3, a4); }
static MAC void call_glGetObjectParameterfvARB(GLhandleARB a0, GLenum a1, const void * a2) { if (!g_gl_functions[406]) { report_missing_gl_function(406); return; } ((void (WINAPI *)(GLhandleARB, GLenum, const void *))g_gl_functions[406])(a0, a1, a2); }
static MAC void call_glGetObjectParameterivAPPLE(GLenum a0, GLuint a1, GLenum a2, const void * a3) { if (!g_gl_functions[407]) { report_missing_gl_function(407); return; } ((void (WINAPI *)(GLenum, GLuint, GLenum, const void *))g_gl_functions[407])(a0, a1, a2, a3); }
static MAC void call_glGetObjectParameterivARB(GLhandleARB a0, GLenum a1, const void * a2) { if (!g_gl_functions[408]) { report_missing_gl_function(408); return; } ((void (WINAPI *)(GLhandleARB, GLenum, const void *))g_gl_functions[408])(a0, a1, a2); }
static MAC void call_glGetPixelMapfv(GLenum a0, const void * a1) { if (!g_gl_functions[409]) { report_missing_gl_function(409); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[409])(a0, a1); }
static MAC void call_glGetPixelMapuiv(GLenum a0, const void * a1) { if (!g_gl_functions[410]) { report_missing_gl_function(410); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[410])(a0, a1); }
static MAC void call_glGetPixelMapusv(GLenum a0, const void * a1) { if (!g_gl_functions[411]) { report_missing_gl_function(411); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[411])(a0, a1); }
static MAC void call_glGetPointerv(GLenum a0, const void * a1) { if (!g_gl_functions[412]) { report_missing_gl_function(412); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[412])(a0, a1); }
static MAC void call_glGetPolygonStipple(const void * a0) { if (!g_gl_functions[413]) { report_missing_gl_function(413); return; } ((void (WINAPI *)(const void *))g_gl_functions[413])(a0); }
static MAC void call_glGetProgramBinary(GLuint a0, GLsizei a1, const void * a2, const void * a3, const void * a4) { if (!g_gl_functions[414]) { report_missing_gl_function(414); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *, const void *, const void *))g_gl_functions[414])(a0, a1, a2, a3, a4); }
static MAC void call_glGetProgramEnvParameterdvARB(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[415]) { report_missing_gl_function(415); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[415])(a0, a1, a2); }
static MAC void call_glGetProgramEnvParameterfvARB(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[416]) { report_missing_gl_function(416); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[416])(a0, a1, a2); }
static MAC void call_glGetProgramInfoLog(GLuint a0, GLsizei a1, const void * a2, const void * a3) { if (!g_gl_functions[417]) { report_missing_gl_function(417); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *, const void *))g_gl_functions[417])(a0, a1, a2, a3); }
static MAC void call_glGetProgramLocalParameterdvARB(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[418]) { report_missing_gl_function(418); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[418])(a0, a1, a2); }
static MAC void call_glGetProgramLocalParameterfvARB(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[419]) { report_missing_gl_function(419); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[419])(a0, a1, a2); }
static MAC void call_glGetProgramPipelineInfoLog(GLuint a0, GLsizei a1, const void * a2, const void * a3) { if (!g_gl_functions[420]) { report_missing_gl_function(420); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *, const void *))g_gl_functions[420])(a0, a1, a2, a3); }
static MAC void call_glGetProgramPipelineiv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[421]) { report_missing_gl_function(421); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[421])(a0, a1, a2); }
static MAC void call_glGetProgramStageiv(GLuint a0, GLenum a1, GLenum a2, const void * a3) { if (!g_gl_functions[422]) { report_missing_gl_function(422); return; } ((void (WINAPI *)(GLuint, GLenum, GLenum, const void *))g_gl_functions[422])(a0, a1, a2, a3); }
static MAC void call_glGetProgramStringARB(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[423]) { report_missing_gl_function(423); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[423])(a0, a1, a2); }
static MAC void call_glGetProgramiv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[424]) { report_missing_gl_function(424); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[424])(a0, a1, a2); }
static MAC void call_glGetProgramivARB(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[425]) { report_missing_gl_function(425); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[425])(a0, a1, a2); }
static MAC void call_glGetQueryIndexediv(GLenum a0, GLuint a1, GLenum a2, const void * a3) { if (!g_gl_functions[426]) { report_missing_gl_function(426); return; } ((void (WINAPI *)(GLenum, GLuint, GLenum, const void *))g_gl_functions[426])(a0, a1, a2, a3); }
static MAC void call_glGetQueryObjecti64v(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[427]) { report_missing_gl_function(427); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[427])(a0, a1, a2); }
static MAC void call_glGetQueryObjecti64vEXT(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[428]) { report_missing_gl_function(428); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[428])(a0, a1, a2); }
static MAC void call_glGetQueryObjectiv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[429]) { report_missing_gl_function(429); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[429])(a0, a1, a2); }
static MAC void call_glGetQueryObjectivARB(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[430]) { report_missing_gl_function(430); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[430])(a0, a1, a2); }
static MAC void call_glGetQueryObjectui64v(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[431]) { report_missing_gl_function(431); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[431])(a0, a1, a2); }
static MAC void call_glGetQueryObjectui64vEXT(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[432]) { report_missing_gl_function(432); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[432])(a0, a1, a2); }
static MAC void call_glGetQueryObjectuiv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[433]) { report_missing_gl_function(433); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[433])(a0, a1, a2); }
static MAC void call_glGetQueryObjectuivARB(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[434]) { report_missing_gl_function(434); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[434])(a0, a1, a2); }
static MAC void call_glGetQueryiv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[435]) { report_missing_gl_function(435); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[435])(a0, a1, a2); }
static MAC void call_glGetQueryivARB(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[436]) { report_missing_gl_function(436); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[436])(a0, a1, a2); }
static MAC void call_glGetRenderbufferParameteriv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[437]) { report_missing_gl_function(437); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[437])(a0, a1, a2); }
static MAC void call_glGetRenderbufferParameterivEXT(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[438]) { report_missing_gl_function(438); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[438])(a0, a1, a2); }
static MAC void call_glGetSamplerParameterIiv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[439]) { report_missing_gl_function(439); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[439])(a0, a1, a2); }
static MAC void call_glGetSamplerParameterIuiv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[440]) { report_missing_gl_function(440); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[440])(a0, a1, a2); }
static MAC void call_glGetSamplerParameterfv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[441]) { report_missing_gl_function(441); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[441])(a0, a1, a2); }
static MAC void call_glGetSamplerParameteriv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[442]) { report_missing_gl_function(442); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[442])(a0, a1, a2); }
static MAC void call_glGetSeparableFilter(GLenum a0, GLenum a1, GLenum a2, const void * a3, const void * a4, const void * a5) { if (!g_gl_functions[443]) { report_missing_gl_function(443); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, const void *, const void *, const void *))g_gl_functions[443])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glGetShaderInfoLog(GLuint a0, GLsizei a1, const void * a2, const void * a3) { if (!g_gl_functions[444]) { report_missing_gl_function(444); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *, const void *))g_gl_functions[444])(a0, a1, a2, a3); }
static MAC void call_glGetShaderPrecisionFormat(GLenum a0, GLenum a1, const void * a2, const void * a3) { if (!g_gl_functions[445]) { report_missing_gl_function(445); return; } ((void (WINAPI *)(GLenum, GLenum, const void *, const void *))g_gl_functions[445])(a0, a1, a2, a3); }
static MAC void call_glGetShaderSource(GLuint a0, GLsizei a1, const void * a2, const void * a3) { if (!g_gl_functions[446]) { report_missing_gl_function(446); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *, const void *))g_gl_functions[446])(a0, a1, a2, a3); }
static MAC void call_glGetShaderSourceARB(GLhandleARB a0, GLsizei a1, const void * a2, const void * a3) { if (!g_gl_functions[447]) { report_missing_gl_function(447); return; } ((void (WINAPI *)(GLhandleARB, GLsizei, const void *, const void *))g_gl_functions[447])(a0, a1, a2, a3); }
static MAC void call_glGetShaderiv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[448]) { report_missing_gl_function(448); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[448])(a0, a1, a2); }
static MAC void * call_glGetString(GLenum a0) { if (!g_gl_functions[449]) { report_missing_gl_function(449); return 0; } return ((void * (WINAPI *)(GLenum))g_gl_functions[449])(a0); }
static MAC void * call_glGetStringi(GLenum a0, GLuint a1) { if (!g_gl_functions[450]) { report_missing_gl_function(450); return 0; } return ((void * (WINAPI *)(GLenum, GLuint))g_gl_functions[450])(a0, a1); }
static MAC GLuint call_glGetSubroutineIndex(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[451]) { report_missing_gl_function(451); return 0; } return ((GLuint (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[451])(a0, a1, a2); }
static MAC GLint call_glGetSubroutineUniformLocation(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[452]) { report_missing_gl_function(452); return 0; } return ((GLint (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[452])(a0, a1, a2); }
static MAC void call_glGetSynciv(GLsync a0, GLenum a1, GLsizei a2, const void * a3, const void * a4) { if (!g_gl_functions[453]) { report_missing_gl_function(453); return; } ((void (WINAPI *)(GLsync, GLenum, GLsizei, const void *, const void *))g_gl_functions[453])(a0, a1, a2, a3, a4); }
static MAC void call_glGetTexEnvfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[454]) { report_missing_gl_function(454); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[454])(a0, a1, a2); }
static MAC void call_glGetTexEnviv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[455]) { report_missing_gl_function(455); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[455])(a0, a1, a2); }
static MAC void call_glGetTexGendv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[456]) { report_missing_gl_function(456); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[456])(a0, a1, a2); }
static MAC void call_glGetTexGenfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[457]) { report_missing_gl_function(457); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[457])(a0, a1, a2); }
static MAC void call_glGetTexGeniv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[458]) { report_missing_gl_function(458); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[458])(a0, a1, a2); }
static MAC void call_glGetTexImage(GLenum a0, GLint a1, GLenum a2, GLenum a3, const void * a4) { if (!g_gl_functions[459]) { report_missing_gl_function(459); return; } ((void (WINAPI *)(GLenum, GLint, GLenum, GLenum, const void *))g_gl_functions[459])(a0, a1, a2, a3, a4); }
static MAC void call_glGetTexLevelParameterfv(GLenum a0, GLint a1, GLenum a2, const void * a3) { if (!g_gl_functions[460]) { report_missing_gl_function(460); return; } ((void (WINAPI *)(GLenum, GLint, GLenum, const void *))g_gl_functions[460])(a0, a1, a2, a3); }
static MAC void call_glGetTexLevelParameteriv(GLenum a0, GLint a1, GLenum a2, const void * a3) { if (!g_gl_functions[461]) { report_missing_gl_function(461); return; } ((void (WINAPI *)(GLenum, GLint, GLenum, const void *))g_gl_functions[461])(a0, a1, a2, a3); }
static MAC void call_glGetTexParameterIiv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[462]) { report_missing_gl_function(462); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[462])(a0, a1, a2); }
static MAC void call_glGetTexParameterIivEXT(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[463]) { report_missing_gl_function(463); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[463])(a0, a1, a2); }
static MAC void call_glGetTexParameterIuiv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[464]) { report_missing_gl_function(464); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[464])(a0, a1, a2); }
static MAC void call_glGetTexParameterIuivEXT(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[465]) { report_missing_gl_function(465); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[465])(a0, a1, a2); }
static MAC void call_glGetTexParameterPointervAPPLE(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[466]) { report_missing_gl_function(466); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[466])(a0, a1, a2); }
static MAC void call_glGetTexParameterfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[467]) { report_missing_gl_function(467); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[467])(a0, a1, a2); }
static MAC void call_glGetTexParameteriv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[468]) { report_missing_gl_function(468); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[468])(a0, a1, a2); }
static MAC void call_glGetTransformFeedbackVarying(GLuint a0, GLuint a1, GLsizei a2, const void * a3, const void * a4, const void * a5, const void * a6) { if (!g_gl_functions[469]) { report_missing_gl_function(469); return; } ((void (WINAPI *)(GLuint, GLuint, GLsizei, const void *, const void *, const void *, const void *))g_gl_functions[469])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glGetTransformFeedbackVaryingEXT(GLuint a0, GLuint a1, GLsizei a2, const void * a3, const void * a4, const void * a5, const void * a6) { if (!g_gl_functions[470]) { report_missing_gl_function(470); return; } ((void (WINAPI *)(GLuint, GLuint, GLsizei, const void *, const void *, const void *, const void *))g_gl_functions[470])(a0, a1, a2, a3, a4, a5, a6); }
static MAC GLuint call_glGetUniformBlockIndex(GLuint a0, const void * a1) { if (!g_gl_functions[471]) { report_missing_gl_function(471); return 0; } return ((GLuint (WINAPI *)(GLuint, const void *))g_gl_functions[471])(a0, a1); }
static MAC GLint call_glGetUniformBufferSizeEXT(GLuint a0, GLint a1) { if (!g_gl_functions[472]) { report_missing_gl_function(472); return 0; } return ((GLint (WINAPI *)(GLuint, GLint))g_gl_functions[472])(a0, a1); }
static MAC void call_glGetUniformIndices(GLuint a0, GLsizei a1, const void * a2, const void * a3) { if (!g_gl_functions[473]) { report_missing_gl_function(473); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *, const void *))g_gl_functions[473])(a0, a1, a2, a3); }
static MAC GLint call_glGetUniformLocation(GLuint a0, const void * a1) { if (!g_gl_functions[474]) { report_missing_gl_function(474); return 0; } return ((GLint (WINAPI *)(GLuint, const void *))g_gl_functions[474])(a0, a1); }
static MAC GLint call_glGetUniformLocationARB(GLhandleARB a0, const void * a1) { if (!g_gl_functions[475]) { report_missing_gl_function(475); return 0; } return ((GLint (WINAPI *)(GLhandleARB, const void *))g_gl_functions[475])(a0, a1); }
static MAC GLintptr call_glGetUniformOffsetEXT(GLuint a0, GLint a1) { if (!g_gl_functions[476]) { report_missing_gl_function(476); return 0; } return ((GLintptr (WINAPI *)(GLuint, GLint))g_gl_functions[476])(a0, a1); }
static MAC void call_glGetUniformSubroutineuiv(GLenum a0, GLint a1, const void * a2) { if (!g_gl_functions[477]) { report_missing_gl_function(477); return; } ((void (WINAPI *)(GLenum, GLint, const void *))g_gl_functions[477])(a0, a1, a2); }
static MAC void call_glGetUniformdv(GLuint a0, GLint a1, const void * a2) { if (!g_gl_functions[478]) { report_missing_gl_function(478); return; } ((void (WINAPI *)(GLuint, GLint, const void *))g_gl_functions[478])(a0, a1, a2); }
static MAC void call_glGetUniformfv(GLuint a0, GLint a1, const void * a2) { if (!g_gl_functions[479]) { report_missing_gl_function(479); return; } ((void (WINAPI *)(GLuint, GLint, const void *))g_gl_functions[479])(a0, a1, a2); }
static MAC void call_glGetUniformfvARB(GLhandleARB a0, GLint a1, const void * a2) { if (!g_gl_functions[480]) { report_missing_gl_function(480); return; } ((void (WINAPI *)(GLhandleARB, GLint, const void *))g_gl_functions[480])(a0, a1, a2); }
static MAC void call_glGetUniformiv(GLuint a0, GLint a1, const void * a2) { if (!g_gl_functions[481]) { report_missing_gl_function(481); return; } ((void (WINAPI *)(GLuint, GLint, const void *))g_gl_functions[481])(a0, a1, a2); }
static MAC void call_glGetUniformivARB(GLhandleARB a0, GLint a1, const void * a2) { if (!g_gl_functions[482]) { report_missing_gl_function(482); return; } ((void (WINAPI *)(GLhandleARB, GLint, const void *))g_gl_functions[482])(a0, a1, a2); }
static MAC void call_glGetUniformuiv(GLuint a0, GLint a1, const void * a2) { if (!g_gl_functions[483]) { report_missing_gl_function(483); return; } ((void (WINAPI *)(GLuint, GLint, const void *))g_gl_functions[483])(a0, a1, a2); }
static MAC void call_glGetUniformuivEXT(GLuint a0, GLint a1, const void * a2) { if (!g_gl_functions[484]) { report_missing_gl_function(484); return; } ((void (WINAPI *)(GLuint, GLint, const void *))g_gl_functions[484])(a0, a1, a2); }
static MAC void call_glGetVertexAttribIiv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[485]) { report_missing_gl_function(485); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[485])(a0, a1, a2); }
static MAC void call_glGetVertexAttribIivEXT(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[486]) { report_missing_gl_function(486); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[486])(a0, a1, a2); }
static MAC void call_glGetVertexAttribIuiv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[487]) { report_missing_gl_function(487); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[487])(a0, a1, a2); }
static MAC void call_glGetVertexAttribIuivEXT(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[488]) { report_missing_gl_function(488); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[488])(a0, a1, a2); }
static MAC void call_glGetVertexAttribLdv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[489]) { report_missing_gl_function(489); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[489])(a0, a1, a2); }
static MAC void call_glGetVertexAttribPointerv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[490]) { report_missing_gl_function(490); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[490])(a0, a1, a2); }
static MAC void call_glGetVertexAttribPointervARB(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[491]) { report_missing_gl_function(491); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[491])(a0, a1, a2); }
static MAC void call_glGetVertexAttribdv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[492]) { report_missing_gl_function(492); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[492])(a0, a1, a2); }
static MAC void call_glGetVertexAttribdvARB(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[493]) { report_missing_gl_function(493); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[493])(a0, a1, a2); }
static MAC void call_glGetVertexAttribfv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[494]) { report_missing_gl_function(494); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[494])(a0, a1, a2); }
static MAC void call_glGetVertexAttribfvARB(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[495]) { report_missing_gl_function(495); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[495])(a0, a1, a2); }
static MAC void call_glGetVertexAttribiv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[496]) { report_missing_gl_function(496); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[496])(a0, a1, a2); }
static MAC void call_glGetVertexAttribivARB(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[497]) { report_missing_gl_function(497); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[497])(a0, a1, a2); }
static MAC void call_glHint(GLenum a0, GLenum a1) { if (!g_gl_functions[498]) { report_missing_gl_function(498); return; } ((void (WINAPI *)(GLenum, GLenum))g_gl_functions[498])(a0, a1); }
static MAC void call_glHistogram(GLenum a0, GLsizei a1, GLenum a2, GLboolean a3) { if (!g_gl_functions[499]) { report_missing_gl_function(499); return; } ((void (WINAPI *)(GLenum, GLsizei, GLenum, GLboolean))g_gl_functions[499])(a0, a1, a2, a3); }
static MAC void call_glIndexMask(GLuint a0) { if (!g_gl_functions[500]) { report_missing_gl_function(500); return; } ((void (WINAPI *)(GLuint))g_gl_functions[500])(a0); }
static MAC void call_glIndexPointer(GLenum a0, GLsizei a1, const void * a2) { if (!g_gl_functions[501]) { report_missing_gl_function(501); return; } ((void (WINAPI *)(GLenum, GLsizei, const void *))g_gl_functions[501])(a0, a1, a2); }
static MAC void call_glIndexd(GLdouble a0) { if (!g_gl_functions[502]) { report_missing_gl_function(502); return; } ((void (WINAPI *)(GLdouble))g_gl_functions[502])(a0); }
static MAC void call_glIndexdv(const void * a0) { if (!g_gl_functions[503]) { report_missing_gl_function(503); return; } ((void (WINAPI *)(const void *))g_gl_functions[503])(a0); }
static MAC void call_glIndexf(GLfloat a0) { if (!g_gl_functions[504]) { report_missing_gl_function(504); return; } ((void (WINAPI *)(GLfloat))g_gl_functions[504])(a0); }
static MAC void call_glIndexfv(const void * a0) { if (!g_gl_functions[505]) { report_missing_gl_function(505); return; } ((void (WINAPI *)(const void *))g_gl_functions[505])(a0); }
static MAC void call_glIndexi(GLint a0) { if (!g_gl_functions[506]) { report_missing_gl_function(506); return; } ((void (WINAPI *)(GLint))g_gl_functions[506])(a0); }
static MAC void call_glIndexiv(const void * a0) { if (!g_gl_functions[507]) { report_missing_gl_function(507); return; } ((void (WINAPI *)(const void *))g_gl_functions[507])(a0); }
static MAC void call_glIndexs(GLshort a0) { if (!g_gl_functions[508]) { report_missing_gl_function(508); return; } ((void (WINAPI *)(GLshort))g_gl_functions[508])(a0); }
static MAC void call_glIndexsv(const void * a0) { if (!g_gl_functions[509]) { report_missing_gl_function(509); return; } ((void (WINAPI *)(const void *))g_gl_functions[509])(a0); }
static MAC void call_glIndexub(GLubyte a0) { if (!g_gl_functions[510]) { report_missing_gl_function(510); return; } ((void (WINAPI *)(GLubyte))g_gl_functions[510])(a0); }
static MAC void call_glIndexubv(const void * a0) { if (!g_gl_functions[511]) { report_missing_gl_function(511); return; } ((void (WINAPI *)(const void *))g_gl_functions[511])(a0); }
static MAC void call_glInitNames(void) { if (!g_gl_functions[512]) { report_missing_gl_function(512); return; } ((void (WINAPI *)(void))g_gl_functions[512])(); }
static MAC void call_glInsertEventMarkerEXT(GLsizei a0, const void * a1) { if (!g_gl_functions[513]) { report_missing_gl_function(513); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[513])(a0, a1); }
static MAC void call_glInterleavedArrays(GLenum a0, GLsizei a1, const void * a2) { if (!g_gl_functions[514]) { report_missing_gl_function(514); return; } ((void (WINAPI *)(GLenum, GLsizei, const void *))g_gl_functions[514])(a0, a1, a2); }
static MAC GLboolean call_glIsBuffer(GLuint a0) { if (!g_gl_functions[515]) { report_missing_gl_function(515); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[515])(a0); }
static MAC GLboolean call_glIsBufferARB(GLuint a0) { if (!g_gl_functions[516]) { report_missing_gl_function(516); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[516])(a0); }
static MAC GLboolean call_glIsEnabled(GLenum a0) { if (!g_gl_functions[517]) { report_missing_gl_function(517); return 0; } return ((GLboolean (WINAPI *)(GLenum))g_gl_functions[517])(a0); }
static MAC GLboolean call_glIsEnabledIndexedEXT(GLenum a0, GLuint a1) { if (!g_gl_functions[518]) { report_missing_gl_function(518); return 0; } return ((GLboolean (WINAPI *)(GLenum, GLuint))g_gl_functions[518])(a0, a1); }
static MAC GLboolean call_glIsEnabledi(GLenum a0, GLuint a1) { if (!g_gl_functions[519]) { report_missing_gl_function(519); return 0; } return ((GLboolean (WINAPI *)(GLenum, GLuint))g_gl_functions[519])(a0, a1); }
static MAC GLboolean call_glIsFenceAPPLE(GLuint a0) { if (!g_gl_functions[520]) { report_missing_gl_function(520); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[520])(a0); }
static MAC GLboolean call_glIsFramebuffer(GLuint a0) { if (!g_gl_functions[521]) { report_missing_gl_function(521); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[521])(a0); }
static MAC GLboolean call_glIsFramebufferEXT(GLuint a0) { if (!g_gl_functions[522]) { report_missing_gl_function(522); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[522])(a0); }
static MAC GLboolean call_glIsList(GLuint a0) { if (!g_gl_functions[523]) { report_missing_gl_function(523); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[523])(a0); }
static MAC GLboolean call_glIsNamedStringARB(GLint a0, const void * a1) { if (!g_gl_functions[524]) { report_missing_gl_function(524); return 0; } return ((GLboolean (WINAPI *)(GLint, const void *))g_gl_functions[524])(a0, a1); }
static MAC GLboolean call_glIsProgram(GLuint a0) { if (!g_gl_functions[525]) { report_missing_gl_function(525); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[525])(a0); }
static MAC GLboolean call_glIsProgramARB(GLuint a0) { if (!g_gl_functions[526]) { report_missing_gl_function(526); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[526])(a0); }
static MAC GLboolean call_glIsProgramPipeline(GLuint a0) { if (!g_gl_functions[527]) { report_missing_gl_function(527); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[527])(a0); }
static MAC GLboolean call_glIsQuery(GLuint a0) { if (!g_gl_functions[528]) { report_missing_gl_function(528); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[528])(a0); }
static MAC GLboolean call_glIsQueryARB(GLuint a0) { if (!g_gl_functions[529]) { report_missing_gl_function(529); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[529])(a0); }
static MAC GLboolean call_glIsRenderbuffer(GLuint a0) { if (!g_gl_functions[530]) { report_missing_gl_function(530); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[530])(a0); }
static MAC GLboolean call_glIsRenderbufferEXT(GLuint a0) { if (!g_gl_functions[531]) { report_missing_gl_function(531); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[531])(a0); }
static MAC GLboolean call_glIsSampler(GLuint a0) { if (!g_gl_functions[532]) { report_missing_gl_function(532); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[532])(a0); }
static MAC GLboolean call_glIsShader(GLuint a0) { if (!g_gl_functions[533]) { report_missing_gl_function(533); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[533])(a0); }
static MAC GLboolean call_glIsSync(GLsync a0) { if (!g_gl_functions[534]) { report_missing_gl_function(534); return 0; } return ((GLboolean (WINAPI *)(GLsync))g_gl_functions[534])(a0); }
static MAC GLboolean call_glIsTexture(GLuint a0) { if (!g_gl_functions[535]) { report_missing_gl_function(535); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[535])(a0); }
static MAC GLboolean call_glIsTransformFeedback(GLuint a0) { if (!g_gl_functions[536]) { report_missing_gl_function(536); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[536])(a0); }
static MAC GLboolean call_glIsVertexArray(GLuint a0) { if (!g_gl_functions[537]) { report_missing_gl_function(537); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[537])(a0); }
static MAC GLboolean call_glIsVertexArrayAPPLE(GLuint a0) { if (!g_gl_functions[538]) { report_missing_gl_function(538); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[538])(a0); }
static MAC GLboolean call_glIsVertexAttribEnabledAPPLE(GLuint a0, GLenum a1) { if (!g_gl_functions[539]) { report_missing_gl_function(539); return 0; } return ((GLboolean (WINAPI *)(GLuint, GLenum))g_gl_functions[539])(a0, a1); }
static MAC void call_glLabelObjectEXT(GLenum a0, GLuint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[540]) { report_missing_gl_function(540); return; } ((void (WINAPI *)(GLenum, GLuint, GLsizei, const void *))g_gl_functions[540])(a0, a1, a2, a3); }
static MAC void call_glLightModelf(GLenum a0, GLfloat a1) { if (!g_gl_functions[541]) { report_missing_gl_function(541); return; } ((void (WINAPI *)(GLenum, GLfloat))g_gl_functions[541])(a0, a1); }
static MAC void call_glLightModelfv(GLenum a0, const void * a1) { if (!g_gl_functions[542]) { report_missing_gl_function(542); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[542])(a0, a1); }
static MAC void call_glLightModeli(GLenum a0, GLint a1) { if (!g_gl_functions[543]) { report_missing_gl_function(543); return; } ((void (WINAPI *)(GLenum, GLint))g_gl_functions[543])(a0, a1); }
static MAC void call_glLightModeliv(GLenum a0, const void * a1) { if (!g_gl_functions[544]) { report_missing_gl_function(544); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[544])(a0, a1); }
static MAC void call_glLightf(GLenum a0, GLenum a1, GLfloat a2) { if (!g_gl_functions[545]) { report_missing_gl_function(545); return; } ((void (WINAPI *)(GLenum, GLenum, GLfloat))g_gl_functions[545])(a0, a1, a2); }
static MAC void call_glLightfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[546]) { report_missing_gl_function(546); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[546])(a0, a1, a2); }
static MAC void call_glLighti(GLenum a0, GLenum a1, GLint a2) { if (!g_gl_functions[547]) { report_missing_gl_function(547); return; } ((void (WINAPI *)(GLenum, GLenum, GLint))g_gl_functions[547])(a0, a1, a2); }
static MAC void call_glLightiv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[548]) { report_missing_gl_function(548); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[548])(a0, a1, a2); }
static MAC void call_glLineStipple(GLint a0, GLushort a1) { if (!g_gl_functions[549]) { report_missing_gl_function(549); return; } ((void (WINAPI *)(GLint, GLushort))g_gl_functions[549])(a0, a1); }
static MAC void call_glLineWidth(GLfloat a0) { if (!g_gl_functions[550]) { report_missing_gl_function(550); return; } ((void (WINAPI *)(GLfloat))g_gl_functions[550])(a0); }
static MAC void call_glLinkProgram(GLuint a0) { if (!g_gl_functions[551]) { report_missing_gl_function(551); return; } ((void (WINAPI *)(GLuint))g_gl_functions[551])(a0); }
static MAC void call_glLinkProgramARB(GLhandleARB a0) { if (!g_gl_functions[552]) { report_missing_gl_function(552); return; } ((void (WINAPI *)(GLhandleARB))g_gl_functions[552])(a0); }
static MAC void call_glListBase(GLuint a0) { if (!g_gl_functions[553]) { report_missing_gl_function(553); return; } ((void (WINAPI *)(GLuint))g_gl_functions[553])(a0); }
static MAC void call_glLoadIdentity(void) { if (!g_gl_functions[554]) { report_missing_gl_function(554); return; } ((void (WINAPI *)(void))g_gl_functions[554])(); }
static MAC void call_glLoadMatrixd(const void * a0) { if (!g_gl_functions[555]) { report_missing_gl_function(555); return; } ((void (WINAPI *)(const void *))g_gl_functions[555])(a0); }
static MAC void call_glLoadMatrixf(const void * a0) { if (!g_gl_functions[556]) { report_missing_gl_function(556); return; } ((void (WINAPI *)(const void *))g_gl_functions[556])(a0); }
static MAC void call_glLoadName(GLuint a0) { if (!g_gl_functions[557]) { report_missing_gl_function(557); return; } ((void (WINAPI *)(GLuint))g_gl_functions[557])(a0); }
static MAC void call_glLoadTransposeMatrixd(const void * a0) { if (!g_gl_functions[558]) { report_missing_gl_function(558); return; } ((void (WINAPI *)(const void *))g_gl_functions[558])(a0); }
static MAC void call_glLoadTransposeMatrixdARB(const void * a0) { if (!g_gl_functions[559]) { report_missing_gl_function(559); return; } ((void (WINAPI *)(const void *))g_gl_functions[559])(a0); }
static MAC void call_glLoadTransposeMatrixf(const void * a0) { if (!g_gl_functions[560]) { report_missing_gl_function(560); return; } ((void (WINAPI *)(const void *))g_gl_functions[560])(a0); }
static MAC void call_glLoadTransposeMatrixfARB(const void * a0) { if (!g_gl_functions[561]) { report_missing_gl_function(561); return; } ((void (WINAPI *)(const void *))g_gl_functions[561])(a0); }
static MAC void call_glLockArraysEXT(GLint a0, GLsizei a1) { if (!g_gl_functions[562]) { report_missing_gl_function(562); return; } ((void (WINAPI *)(GLint, GLsizei))g_gl_functions[562])(a0, a1); }
static MAC void call_glLogicOp(GLenum a0) { if (!g_gl_functions[563]) { report_missing_gl_function(563); return; } ((void (WINAPI *)(GLenum))g_gl_functions[563])(a0); }
static MAC void call_glMap1d(GLenum a0, GLdouble a1, GLdouble a2, GLint a3, GLint a4, const void * a5) { if (!g_gl_functions[564]) { report_missing_gl_function(564); return; } ((void (WINAPI *)(GLenum, GLdouble, GLdouble, GLint, GLint, const void *))g_gl_functions[564])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glMap1f(GLenum a0, GLfloat a1, GLfloat a2, GLint a3, GLint a4, const void * a5) { if (!g_gl_functions[565]) { report_missing_gl_function(565); return; } ((void (WINAPI *)(GLenum, GLfloat, GLfloat, GLint, GLint, const void *))g_gl_functions[565])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glMap2d(GLenum a0, GLdouble a1, GLdouble a2, GLint a3, GLint a4, GLdouble a5, GLdouble a6, GLint a7, GLint a8, const void * a9) { if (!g_gl_functions[566]) { report_missing_gl_function(566); return; } ((void (WINAPI *)(GLenum, GLdouble, GLdouble, GLint, GLint, GLdouble, GLdouble, GLint, GLint, const void *))g_gl_functions[566])(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9); }
static MAC void call_glMap2f(GLenum a0, GLfloat a1, GLfloat a2, GLint a3, GLint a4, GLfloat a5, GLfloat a6, GLint a7, GLint a8, const void * a9) { if (!g_gl_functions[567]) { report_missing_gl_function(567); return; } ((void (WINAPI *)(GLenum, GLfloat, GLfloat, GLint, GLint, GLfloat, GLfloat, GLint, GLint, const void *))g_gl_functions[567])(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9); }
static MAC void * call_glMapBuffer(GLenum a0, GLenum a1) { if (!g_gl_functions[568]) { report_missing_gl_function(568); return 0; } return ((void * (WINAPI *)(GLenum, GLenum))g_gl_functions[568])(a0, a1); }
static MAC void * call_glMapBufferARB(GLenum a0, GLenum a1) { if (!g_gl_functions[569]) { report_missing_gl_function(569); return 0; } return ((void * (WINAPI *)(GLenum, GLenum))g_gl_functions[569])(a0, a1); }
static MAC void * call_glMapBufferRange(GLenum a0, GLintptr a1, GLsizeiptr a2, GLbitfield a3) { if (!g_gl_functions[570]) { report_missing_gl_function(570); return 0; } return ((void * (WINAPI *)(GLenum, GLintptr, GLsizeiptr, GLbitfield))g_gl_functions[570])(a0, a1, a2, a3); }
static MAC void call_glMapGrid1d(GLint a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[571]) { report_missing_gl_function(571); return; } ((void (WINAPI *)(GLint, GLdouble, GLdouble))g_gl_functions[571])(a0, a1, a2); }
static MAC void call_glMapGrid1f(GLint a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[572]) { report_missing_gl_function(572); return; } ((void (WINAPI *)(GLint, GLfloat, GLfloat))g_gl_functions[572])(a0, a1, a2); }
static MAC void call_glMapGrid2d(GLint a0, GLdouble a1, GLdouble a2, GLint a3, GLdouble a4, GLdouble a5) { if (!g_gl_functions[573]) { report_missing_gl_function(573); return; } ((void (WINAPI *)(GLint, GLdouble, GLdouble, GLint, GLdouble, GLdouble))g_gl_functions[573])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glMapGrid2f(GLint a0, GLfloat a1, GLfloat a2, GLint a3, GLfloat a4, GLfloat a5) { if (!g_gl_functions[574]) { report_missing_gl_function(574); return; } ((void (WINAPI *)(GLint, GLfloat, GLfloat, GLint, GLfloat, GLfloat))g_gl_functions[574])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glMapVertexAttrib1dAPPLE(GLuint a0, GLuint a1, GLdouble a2, GLdouble a3, GLint a4, GLint a5, const void * a6) { if (!g_gl_functions[575]) { report_missing_gl_function(575); return; } ((void (WINAPI *)(GLuint, GLuint, GLdouble, GLdouble, GLint, GLint, const void *))g_gl_functions[575])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glMapVertexAttrib1fAPPLE(GLuint a0, GLuint a1, GLfloat a2, GLfloat a3, GLint a4, GLint a5, const void * a6) { if (!g_gl_functions[576]) { report_missing_gl_function(576); return; } ((void (WINAPI *)(GLuint, GLuint, GLfloat, GLfloat, GLint, GLint, const void *))g_gl_functions[576])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glMapVertexAttrib2dAPPLE(GLuint a0, GLuint a1, GLdouble a2, GLdouble a3, GLint a4, GLint a5, GLdouble a6, GLdouble a7, GLint a8, GLint a9, const void * a10) { if (!g_gl_functions[577]) { report_missing_gl_function(577); return; } ((void (WINAPI *)(GLuint, GLuint, GLdouble, GLdouble, GLint, GLint, GLdouble, GLdouble, GLint, GLint, const void *))g_gl_functions[577])(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10); }
static MAC void call_glMapVertexAttrib2fAPPLE(GLuint a0, GLuint a1, GLfloat a2, GLfloat a3, GLint a4, GLint a5, GLfloat a6, GLfloat a7, GLint a8, GLint a9, const void * a10) { if (!g_gl_functions[578]) { report_missing_gl_function(578); return; } ((void (WINAPI *)(GLuint, GLuint, GLfloat, GLfloat, GLint, GLint, GLfloat, GLfloat, GLint, GLint, const void *))g_gl_functions[578])(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10); }
static MAC void call_glMaterialf(GLenum a0, GLenum a1, GLfloat a2) { if (!g_gl_functions[579]) { report_missing_gl_function(579); return; } ((void (WINAPI *)(GLenum, GLenum, GLfloat))g_gl_functions[579])(a0, a1, a2); }
static MAC void call_glMaterialfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[580]) { report_missing_gl_function(580); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[580])(a0, a1, a2); }
static MAC void call_glMateriali(GLenum a0, GLenum a1, GLint a2) { if (!g_gl_functions[581]) { report_missing_gl_function(581); return; } ((void (WINAPI *)(GLenum, GLenum, GLint))g_gl_functions[581])(a0, a1, a2); }
static MAC void call_glMaterialiv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[582]) { report_missing_gl_function(582); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[582])(a0, a1, a2); }
static MAC void call_glMatrixMode(GLenum a0) { if (!g_gl_functions[583]) { report_missing_gl_function(583); return; } ((void (WINAPI *)(GLenum))g_gl_functions[583])(a0); }
static MAC void call_glMinSampleShading(GLfloat a0) { if (!g_gl_functions[584]) { report_missing_gl_function(584); return; } ((void (WINAPI *)(GLfloat))g_gl_functions[584])(a0); }
static MAC void call_glMinSampleShadingARB(GLfloat a0) { if (!g_gl_functions[585]) { report_missing_gl_function(585); return; } ((void (WINAPI *)(GLfloat))g_gl_functions[585])(a0); }
static MAC void call_glMinmax(GLenum a0, GLenum a1, GLboolean a2) { if (!g_gl_functions[586]) { report_missing_gl_function(586); return; } ((void (WINAPI *)(GLenum, GLenum, GLboolean))g_gl_functions[586])(a0, a1, a2); }
static MAC void call_glMultMatrixd(const void * a0) { if (!g_gl_functions[587]) { report_missing_gl_function(587); return; } ((void (WINAPI *)(const void *))g_gl_functions[587])(a0); }
static MAC void call_glMultMatrixf(const void * a0) { if (!g_gl_functions[588]) { report_missing_gl_function(588); return; } ((void (WINAPI *)(const void *))g_gl_functions[588])(a0); }
static MAC void call_glMultTransposeMatrixd(const void * a0) { if (!g_gl_functions[589]) { report_missing_gl_function(589); return; } ((void (WINAPI *)(const void *))g_gl_functions[589])(a0); }
static MAC void call_glMultTransposeMatrixdARB(const void * a0) { if (!g_gl_functions[590]) { report_missing_gl_function(590); return; } ((void (WINAPI *)(const void *))g_gl_functions[590])(a0); }
static MAC void call_glMultTransposeMatrixf(const void * a0) { if (!g_gl_functions[591]) { report_missing_gl_function(591); return; } ((void (WINAPI *)(const void *))g_gl_functions[591])(a0); }
static MAC void call_glMultTransposeMatrixfARB(const void * a0) { if (!g_gl_functions[592]) { report_missing_gl_function(592); return; } ((void (WINAPI *)(const void *))g_gl_functions[592])(a0); }
static MAC void call_glMultiDrawArrays(GLenum a0, const void * a1, const void * a2, GLsizei a3) { if (!g_gl_functions[593]) { report_missing_gl_function(593); return; } ((void (WINAPI *)(GLenum, const void *, const void *, GLsizei))g_gl_functions[593])(a0, a1, a2, a3); }
static MAC void call_glMultiDrawArraysEXT(GLenum a0, const void * a1, const void * a2, GLsizei a3) { if (!g_gl_functions[594]) { report_missing_gl_function(594); return; } ((void (WINAPI *)(GLenum, const void *, const void *, GLsizei))g_gl_functions[594])(a0, a1, a2, a3); }
static MAC void call_glMultiDrawElementArrayAPPLE(GLenum a0, const void * a1, const void * a2, GLsizei a3) { if (!g_gl_functions[595]) { report_missing_gl_function(595); return; } ((void (WINAPI *)(GLenum, const void *, const void *, GLsizei))g_gl_functions[595])(a0, a1, a2, a3); }
static MAC void call_glMultiDrawElements(GLenum a0, const void * a1, GLenum a2, const void * a3, GLsizei a4) { if (!g_gl_functions[596]) { report_missing_gl_function(596); return; } ((void (WINAPI *)(GLenum, const void *, GLenum, const void *, GLsizei))g_gl_functions[596])(a0, a1, a2, a3, a4); }
static MAC void call_glMultiDrawElementsBaseVertex(GLenum a0, const void * a1, GLenum a2, const void * a3, GLsizei a4, const void * a5) { if (!g_gl_functions[597]) { report_missing_gl_function(597); return; } ((void (WINAPI *)(GLenum, const void *, GLenum, const void *, GLsizei, const void *))g_gl_functions[597])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glMultiDrawElementsEXT(GLenum a0, const void * a1, GLenum a2, const void * a3, GLsizei a4) { if (!g_gl_functions[598]) { report_missing_gl_function(598); return; } ((void (WINAPI *)(GLenum, const void *, GLenum, const void *, GLsizei))g_gl_functions[598])(a0, a1, a2, a3, a4); }
static MAC void call_glMultiDrawElementsIndirectAPPLE(GLenum a0, GLenum a1, const void * a2, GLsizei a3, GLsizei a4) { if (!g_gl_functions[599]) { report_missing_gl_function(599); return; } ((void (WINAPI *)(GLenum, GLenum, const void *, GLsizei, GLsizei))g_gl_functions[599])(a0, a1, a2, a3, a4); }
static MAC void call_glMultiDrawRangeElementArrayAPPLE(GLenum a0, GLuint a1, GLuint a2, const void * a3, const void * a4, GLsizei a5) { if (!g_gl_functions[600]) { report_missing_gl_function(600); return; } ((void (WINAPI *)(GLenum, GLuint, GLuint, const void *, const void *, GLsizei))g_gl_functions[600])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glMultiTexCoord1d(GLenum a0, GLdouble a1) { if (!g_gl_functions[601]) { report_missing_gl_function(601); return; } ((void (WINAPI *)(GLenum, GLdouble))g_gl_functions[601])(a0, a1); }
static MAC void call_glMultiTexCoord1dARB(GLenum a0, GLdouble a1) { if (!g_gl_functions[602]) { report_missing_gl_function(602); return; } ((void (WINAPI *)(GLenum, GLdouble))g_gl_functions[602])(a0, a1); }
static MAC void call_glMultiTexCoord1dv(GLenum a0, const void * a1) { if (!g_gl_functions[603]) { report_missing_gl_function(603); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[603])(a0, a1); }
static MAC void call_glMultiTexCoord1dvARB(GLenum a0, const void * a1) { if (!g_gl_functions[604]) { report_missing_gl_function(604); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[604])(a0, a1); }
static MAC void call_glMultiTexCoord1f(GLenum a0, GLfloat a1) { if (!g_gl_functions[605]) { report_missing_gl_function(605); return; } ((void (WINAPI *)(GLenum, GLfloat))g_gl_functions[605])(a0, a1); }
static MAC void call_glMultiTexCoord1fARB(GLenum a0, GLfloat a1) { if (!g_gl_functions[606]) { report_missing_gl_function(606); return; } ((void (WINAPI *)(GLenum, GLfloat))g_gl_functions[606])(a0, a1); }
static MAC void call_glMultiTexCoord1fv(GLenum a0, const void * a1) { if (!g_gl_functions[607]) { report_missing_gl_function(607); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[607])(a0, a1); }
static MAC void call_glMultiTexCoord1fvARB(GLenum a0, const void * a1) { if (!g_gl_functions[608]) { report_missing_gl_function(608); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[608])(a0, a1); }
static MAC void call_glMultiTexCoord1i(GLenum a0, GLint a1) { if (!g_gl_functions[609]) { report_missing_gl_function(609); return; } ((void (WINAPI *)(GLenum, GLint))g_gl_functions[609])(a0, a1); }
static MAC void call_glMultiTexCoord1iARB(GLenum a0, GLint a1) { if (!g_gl_functions[610]) { report_missing_gl_function(610); return; } ((void (WINAPI *)(GLenum, GLint))g_gl_functions[610])(a0, a1); }
static MAC void call_glMultiTexCoord1iv(GLenum a0, const void * a1) { if (!g_gl_functions[611]) { report_missing_gl_function(611); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[611])(a0, a1); }
static MAC void call_glMultiTexCoord1ivARB(GLenum a0, const void * a1) { if (!g_gl_functions[612]) { report_missing_gl_function(612); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[612])(a0, a1); }
static MAC void call_glMultiTexCoord1s(GLenum a0, GLshort a1) { if (!g_gl_functions[613]) { report_missing_gl_function(613); return; } ((void (WINAPI *)(GLenum, GLshort))g_gl_functions[613])(a0, a1); }
static MAC void call_glMultiTexCoord1sARB(GLenum a0, GLshort a1) { if (!g_gl_functions[614]) { report_missing_gl_function(614); return; } ((void (WINAPI *)(GLenum, GLshort))g_gl_functions[614])(a0, a1); }
static MAC void call_glMultiTexCoord1sv(GLenum a0, const void * a1) { if (!g_gl_functions[615]) { report_missing_gl_function(615); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[615])(a0, a1); }
static MAC void call_glMultiTexCoord1svARB(GLenum a0, const void * a1) { if (!g_gl_functions[616]) { report_missing_gl_function(616); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[616])(a0, a1); }
static MAC void call_glMultiTexCoord2d(GLenum a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[617]) { report_missing_gl_function(617); return; } ((void (WINAPI *)(GLenum, GLdouble, GLdouble))g_gl_functions[617])(a0, a1, a2); }
static MAC void call_glMultiTexCoord2dARB(GLenum a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[618]) { report_missing_gl_function(618); return; } ((void (WINAPI *)(GLenum, GLdouble, GLdouble))g_gl_functions[618])(a0, a1, a2); }
static MAC void call_glMultiTexCoord2dv(GLenum a0, const void * a1) { if (!g_gl_functions[619]) { report_missing_gl_function(619); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[619])(a0, a1); }
static MAC void call_glMultiTexCoord2dvARB(GLenum a0, const void * a1) { if (!g_gl_functions[620]) { report_missing_gl_function(620); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[620])(a0, a1); }
static MAC void call_glMultiTexCoord2f(GLenum a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[621]) { report_missing_gl_function(621); return; } ((void (WINAPI *)(GLenum, GLfloat, GLfloat))g_gl_functions[621])(a0, a1, a2); }
static MAC void call_glMultiTexCoord2fARB(GLenum a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[622]) { report_missing_gl_function(622); return; } ((void (WINAPI *)(GLenum, GLfloat, GLfloat))g_gl_functions[622])(a0, a1, a2); }
static MAC void call_glMultiTexCoord2fv(GLenum a0, const void * a1) { if (!g_gl_functions[623]) { report_missing_gl_function(623); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[623])(a0, a1); }
static MAC void call_glMultiTexCoord2fvARB(GLenum a0, const void * a1) { if (!g_gl_functions[624]) { report_missing_gl_function(624); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[624])(a0, a1); }
static MAC void call_glMultiTexCoord2i(GLenum a0, GLint a1, GLint a2) { if (!g_gl_functions[625]) { report_missing_gl_function(625); return; } ((void (WINAPI *)(GLenum, GLint, GLint))g_gl_functions[625])(a0, a1, a2); }
static MAC void call_glMultiTexCoord2iARB(GLenum a0, GLint a1, GLint a2) { if (!g_gl_functions[626]) { report_missing_gl_function(626); return; } ((void (WINAPI *)(GLenum, GLint, GLint))g_gl_functions[626])(a0, a1, a2); }
static MAC void call_glMultiTexCoord2iv(GLenum a0, const void * a1) { if (!g_gl_functions[627]) { report_missing_gl_function(627); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[627])(a0, a1); }
static MAC void call_glMultiTexCoord2ivARB(GLenum a0, const void * a1) { if (!g_gl_functions[628]) { report_missing_gl_function(628); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[628])(a0, a1); }
static MAC void call_glMultiTexCoord2s(GLenum a0, GLshort a1, GLshort a2) { if (!g_gl_functions[629]) { report_missing_gl_function(629); return; } ((void (WINAPI *)(GLenum, GLshort, GLshort))g_gl_functions[629])(a0, a1, a2); }
static MAC void call_glMultiTexCoord2sARB(GLenum a0, GLshort a1, GLshort a2) { if (!g_gl_functions[630]) { report_missing_gl_function(630); return; } ((void (WINAPI *)(GLenum, GLshort, GLshort))g_gl_functions[630])(a0, a1, a2); }
static MAC void call_glMultiTexCoord2sv(GLenum a0, const void * a1) { if (!g_gl_functions[631]) { report_missing_gl_function(631); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[631])(a0, a1); }
static MAC void call_glMultiTexCoord2svARB(GLenum a0, const void * a1) { if (!g_gl_functions[632]) { report_missing_gl_function(632); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[632])(a0, a1); }
static MAC void call_glMultiTexCoord3d(GLenum a0, GLdouble a1, GLdouble a2, GLdouble a3) { if (!g_gl_functions[633]) { report_missing_gl_function(633); return; } ((void (WINAPI *)(GLenum, GLdouble, GLdouble, GLdouble))g_gl_functions[633])(a0, a1, a2, a3); }
static MAC void call_glMultiTexCoord3dARB(GLenum a0, GLdouble a1, GLdouble a2, GLdouble a3) { if (!g_gl_functions[634]) { report_missing_gl_function(634); return; } ((void (WINAPI *)(GLenum, GLdouble, GLdouble, GLdouble))g_gl_functions[634])(a0, a1, a2, a3); }
static MAC void call_glMultiTexCoord3dv(GLenum a0, const void * a1) { if (!g_gl_functions[635]) { report_missing_gl_function(635); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[635])(a0, a1); }
static MAC void call_glMultiTexCoord3dvARB(GLenum a0, const void * a1) { if (!g_gl_functions[636]) { report_missing_gl_function(636); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[636])(a0, a1); }
static MAC void call_glMultiTexCoord3f(GLenum a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[637]) { report_missing_gl_function(637); return; } ((void (WINAPI *)(GLenum, GLfloat, GLfloat, GLfloat))g_gl_functions[637])(a0, a1, a2, a3); }
static MAC void call_glMultiTexCoord3fARB(GLenum a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[638]) { report_missing_gl_function(638); return; } ((void (WINAPI *)(GLenum, GLfloat, GLfloat, GLfloat))g_gl_functions[638])(a0, a1, a2, a3); }
static MAC void call_glMultiTexCoord3fv(GLenum a0, const void * a1) { if (!g_gl_functions[639]) { report_missing_gl_function(639); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[639])(a0, a1); }
static MAC void call_glMultiTexCoord3fvARB(GLenum a0, const void * a1) { if (!g_gl_functions[640]) { report_missing_gl_function(640); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[640])(a0, a1); }
static MAC void call_glMultiTexCoord3i(GLenum a0, GLint a1, GLint a2, GLint a3) { if (!g_gl_functions[641]) { report_missing_gl_function(641); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLint))g_gl_functions[641])(a0, a1, a2, a3); }
static MAC void call_glMultiTexCoord3iARB(GLenum a0, GLint a1, GLint a2, GLint a3) { if (!g_gl_functions[642]) { report_missing_gl_function(642); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLint))g_gl_functions[642])(a0, a1, a2, a3); }
static MAC void call_glMultiTexCoord3iv(GLenum a0, const void * a1) { if (!g_gl_functions[643]) { report_missing_gl_function(643); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[643])(a0, a1); }
static MAC void call_glMultiTexCoord3ivARB(GLenum a0, const void * a1) { if (!g_gl_functions[644]) { report_missing_gl_function(644); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[644])(a0, a1); }
static MAC void call_glMultiTexCoord3s(GLenum a0, GLshort a1, GLshort a2, GLshort a3) { if (!g_gl_functions[645]) { report_missing_gl_function(645); return; } ((void (WINAPI *)(GLenum, GLshort, GLshort, GLshort))g_gl_functions[645])(a0, a1, a2, a3); }
static MAC void call_glMultiTexCoord3sARB(GLenum a0, GLshort a1, GLshort a2, GLshort a3) { if (!g_gl_functions[646]) { report_missing_gl_function(646); return; } ((void (WINAPI *)(GLenum, GLshort, GLshort, GLshort))g_gl_functions[646])(a0, a1, a2, a3); }
static MAC void call_glMultiTexCoord3sv(GLenum a0, const void * a1) { if (!g_gl_functions[647]) { report_missing_gl_function(647); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[647])(a0, a1); }
static MAC void call_glMultiTexCoord3svARB(GLenum a0, const void * a1) { if (!g_gl_functions[648]) { report_missing_gl_function(648); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[648])(a0, a1); }
static MAC void call_glMultiTexCoord4d(GLenum a0, GLdouble a1, GLdouble a2, GLdouble a3, GLdouble a4) { if (!g_gl_functions[649]) { report_missing_gl_function(649); return; } ((void (WINAPI *)(GLenum, GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[649])(a0, a1, a2, a3, a4); }
static MAC void call_glMultiTexCoord4dARB(GLenum a0, GLdouble a1, GLdouble a2, GLdouble a3, GLdouble a4) { if (!g_gl_functions[650]) { report_missing_gl_function(650); return; } ((void (WINAPI *)(GLenum, GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[650])(a0, a1, a2, a3, a4); }
static MAC void call_glMultiTexCoord4dv(GLenum a0, const void * a1) { if (!g_gl_functions[651]) { report_missing_gl_function(651); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[651])(a0, a1); }
static MAC void call_glMultiTexCoord4dvARB(GLenum a0, const void * a1) { if (!g_gl_functions[652]) { report_missing_gl_function(652); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[652])(a0, a1); }
static MAC void call_glMultiTexCoord4f(GLenum a0, GLfloat a1, GLfloat a2, GLfloat a3, GLfloat a4) { if (!g_gl_functions[653]) { report_missing_gl_function(653); return; } ((void (WINAPI *)(GLenum, GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[653])(a0, a1, a2, a3, a4); }
static MAC void call_glMultiTexCoord4fARB(GLenum a0, GLfloat a1, GLfloat a2, GLfloat a3, GLfloat a4) { if (!g_gl_functions[654]) { report_missing_gl_function(654); return; } ((void (WINAPI *)(GLenum, GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[654])(a0, a1, a2, a3, a4); }
static MAC void call_glMultiTexCoord4fv(GLenum a0, const void * a1) { if (!g_gl_functions[655]) { report_missing_gl_function(655); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[655])(a0, a1); }
static MAC void call_glMultiTexCoord4fvARB(GLenum a0, const void * a1) { if (!g_gl_functions[656]) { report_missing_gl_function(656); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[656])(a0, a1); }
static MAC void call_glMultiTexCoord4i(GLenum a0, GLint a1, GLint a2, GLint a3, GLint a4) { if (!g_gl_functions[657]) { report_missing_gl_function(657); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLint, GLint))g_gl_functions[657])(a0, a1, a2, a3, a4); }
static MAC void call_glMultiTexCoord4iARB(GLenum a0, GLint a1, GLint a2, GLint a3, GLint a4) { if (!g_gl_functions[658]) { report_missing_gl_function(658); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLint, GLint))g_gl_functions[658])(a0, a1, a2, a3, a4); }
static MAC void call_glMultiTexCoord4iv(GLenum a0, const void * a1) { if (!g_gl_functions[659]) { report_missing_gl_function(659); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[659])(a0, a1); }
static MAC void call_glMultiTexCoord4ivARB(GLenum a0, const void * a1) { if (!g_gl_functions[660]) { report_missing_gl_function(660); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[660])(a0, a1); }
static MAC void call_glMultiTexCoord4s(GLenum a0, GLshort a1, GLshort a2, GLshort a3, GLshort a4) { if (!g_gl_functions[661]) { report_missing_gl_function(661); return; } ((void (WINAPI *)(GLenum, GLshort, GLshort, GLshort, GLshort))g_gl_functions[661])(a0, a1, a2, a3, a4); }
static MAC void call_glMultiTexCoord4sARB(GLenum a0, GLshort a1, GLshort a2, GLshort a3, GLshort a4) { if (!g_gl_functions[662]) { report_missing_gl_function(662); return; } ((void (WINAPI *)(GLenum, GLshort, GLshort, GLshort, GLshort))g_gl_functions[662])(a0, a1, a2, a3, a4); }
static MAC void call_glMultiTexCoord4sv(GLenum a0, const void * a1) { if (!g_gl_functions[663]) { report_missing_gl_function(663); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[663])(a0, a1); }
static MAC void call_glMultiTexCoord4svARB(GLenum a0, const void * a1) { if (!g_gl_functions[664]) { report_missing_gl_function(664); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[664])(a0, a1); }
static MAC void call_glNamedStringARB(GLenum a0, GLint a1, const void * a2, GLint a3, const void * a4) { if (!g_gl_functions[665]) { report_missing_gl_function(665); return; } ((void (WINAPI *)(GLenum, GLint, const void *, GLint, const void *))g_gl_functions[665])(a0, a1, a2, a3, a4); }
static MAC void call_glNewList(GLuint a0, GLenum a1) { if (!g_gl_functions[666]) { report_missing_gl_function(666); return; } ((void (WINAPI *)(GLuint, GLenum))g_gl_functions[666])(a0, a1); }
static MAC void call_glNormal3b(GLbyte a0, GLbyte a1, GLbyte a2) { if (!g_gl_functions[667]) { report_missing_gl_function(667); return; } ((void (WINAPI *)(GLbyte, GLbyte, GLbyte))g_gl_functions[667])(a0, a1, a2); }
static MAC void call_glNormal3bv(const void * a0) { if (!g_gl_functions[668]) { report_missing_gl_function(668); return; } ((void (WINAPI *)(const void *))g_gl_functions[668])(a0); }
static MAC void call_glNormal3d(GLdouble a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[669]) { report_missing_gl_function(669); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble))g_gl_functions[669])(a0, a1, a2); }
static MAC void call_glNormal3dv(const void * a0) { if (!g_gl_functions[670]) { report_missing_gl_function(670); return; } ((void (WINAPI *)(const void *))g_gl_functions[670])(a0); }
static MAC void call_glNormal3f(GLfloat a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[671]) { report_missing_gl_function(671); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat))g_gl_functions[671])(a0, a1, a2); }
static MAC void call_glNormal3fv(const void * a0) { if (!g_gl_functions[672]) { report_missing_gl_function(672); return; } ((void (WINAPI *)(const void *))g_gl_functions[672])(a0); }
static MAC void call_glNormal3i(GLint a0, GLint a1, GLint a2) { if (!g_gl_functions[673]) { report_missing_gl_function(673); return; } ((void (WINAPI *)(GLint, GLint, GLint))g_gl_functions[673])(a0, a1, a2); }
static MAC void call_glNormal3iv(const void * a0) { if (!g_gl_functions[674]) { report_missing_gl_function(674); return; } ((void (WINAPI *)(const void *))g_gl_functions[674])(a0); }
static MAC void call_glNormal3s(GLshort a0, GLshort a1, GLshort a2) { if (!g_gl_functions[675]) { report_missing_gl_function(675); return; } ((void (WINAPI *)(GLshort, GLshort, GLshort))g_gl_functions[675])(a0, a1, a2); }
static MAC void call_glNormal3sv(const void * a0) { if (!g_gl_functions[676]) { report_missing_gl_function(676); return; } ((void (WINAPI *)(const void *))g_gl_functions[676])(a0); }
static MAC void call_glNormalPointer(GLenum a0, GLsizei a1, const void * a2) { if (!g_gl_functions[677]) { report_missing_gl_function(677); return; } ((void (WINAPI *)(GLenum, GLsizei, const void *))g_gl_functions[677])(a0, a1, a2); }
static MAC GLenum call_glObjectPurgeableAPPLE(GLenum a0, GLuint a1, GLenum a2) { if (!g_gl_functions[678]) { report_missing_gl_function(678); return 0; } return ((GLenum (WINAPI *)(GLenum, GLuint, GLenum))g_gl_functions[678])(a0, a1, a2); }
static MAC GLenum call_glObjectUnpurgeableAPPLE(GLenum a0, GLuint a1, GLenum a2) { if (!g_gl_functions[679]) { report_missing_gl_function(679); return 0; } return ((GLenum (WINAPI *)(GLenum, GLuint, GLenum))g_gl_functions[679])(a0, a1, a2); }
static MAC void call_glOrtho(GLdouble a0, GLdouble a1, GLdouble a2, GLdouble a3, GLdouble a4, GLdouble a5) { if (!g_gl_functions[680]) { report_missing_gl_function(680); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[680])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glPNTrianglesfATI(GLenum a0, GLfloat a1) { if (!g_gl_functions[681]) { report_missing_gl_function(681); return; } ((void (WINAPI *)(GLenum, GLfloat))g_gl_functions[681])(a0, a1); }
static MAC void call_glPNTrianglesiATI(GLenum a0, GLint a1) { if (!g_gl_functions[682]) { report_missing_gl_function(682); return; } ((void (WINAPI *)(GLenum, GLint))g_gl_functions[682])(a0, a1); }
static MAC void call_glPassThrough(GLfloat a0) { if (!g_gl_functions[683]) { report_missing_gl_function(683); return; } ((void (WINAPI *)(GLfloat))g_gl_functions[683])(a0); }
static MAC void call_glPatchParameterfv(GLenum a0, const void * a1) { if (!g_gl_functions[684]) { report_missing_gl_function(684); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[684])(a0, a1); }
static MAC void call_glPatchParameteri(GLenum a0, GLint a1) { if (!g_gl_functions[685]) { report_missing_gl_function(685); return; } ((void (WINAPI *)(GLenum, GLint))g_gl_functions[685])(a0, a1); }
static MAC void call_glPauseTransformFeedback(void) { if (!g_gl_functions[686]) { report_missing_gl_function(686); return; } ((void (WINAPI *)(void))g_gl_functions[686])(); }
static MAC void call_glPixelMapfv(GLenum a0, GLsizei a1, const void * a2) { if (!g_gl_functions[687]) { report_missing_gl_function(687); return; } ((void (WINAPI *)(GLenum, GLsizei, const void *))g_gl_functions[687])(a0, a1, a2); }
static MAC void call_glPixelMapuiv(GLenum a0, GLsizei a1, const void * a2) { if (!g_gl_functions[688]) { report_missing_gl_function(688); return; } ((void (WINAPI *)(GLenum, GLsizei, const void *))g_gl_functions[688])(a0, a1, a2); }
static MAC void call_glPixelMapusv(GLenum a0, GLsizei a1, const void * a2) { if (!g_gl_functions[689]) { report_missing_gl_function(689); return; } ((void (WINAPI *)(GLenum, GLsizei, const void *))g_gl_functions[689])(a0, a1, a2); }
static MAC void call_glPixelStoref(GLenum a0, GLfloat a1) { if (!g_gl_functions[690]) { report_missing_gl_function(690); return; } ((void (WINAPI *)(GLenum, GLfloat))g_gl_functions[690])(a0, a1); }
static MAC void call_glPixelStorei(GLenum a0, GLint a1) { if (!g_gl_functions[691]) { report_missing_gl_function(691); return; } ((void (WINAPI *)(GLenum, GLint))g_gl_functions[691])(a0, a1); }
static MAC void call_glPixelTransferf(GLenum a0, GLfloat a1) { if (!g_gl_functions[692]) { report_missing_gl_function(692); return; } ((void (WINAPI *)(GLenum, GLfloat))g_gl_functions[692])(a0, a1); }
static MAC void call_glPixelTransferi(GLenum a0, GLint a1) { if (!g_gl_functions[693]) { report_missing_gl_function(693); return; } ((void (WINAPI *)(GLenum, GLint))g_gl_functions[693])(a0, a1); }
static MAC void call_glPixelZoom(GLfloat a0, GLfloat a1) { if (!g_gl_functions[694]) { report_missing_gl_function(694); return; } ((void (WINAPI *)(GLfloat, GLfloat))g_gl_functions[694])(a0, a1); }
static MAC void call_glPointParameterf(GLenum a0, GLfloat a1) { if (!g_gl_functions[695]) { report_missing_gl_function(695); return; } ((void (WINAPI *)(GLenum, GLfloat))g_gl_functions[695])(a0, a1); }
static MAC void call_glPointParameterfARB(GLenum a0, GLfloat a1) { if (!g_gl_functions[696]) { report_missing_gl_function(696); return; } ((void (WINAPI *)(GLenum, GLfloat))g_gl_functions[696])(a0, a1); }
static MAC void call_glPointParameterfv(GLenum a0, const void * a1) { if (!g_gl_functions[697]) { report_missing_gl_function(697); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[697])(a0, a1); }
static MAC void call_glPointParameterfvARB(GLenum a0, const void * a1) { if (!g_gl_functions[698]) { report_missing_gl_function(698); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[698])(a0, a1); }
static MAC void call_glPointParameteri(GLenum a0, GLint a1) { if (!g_gl_functions[699]) { report_missing_gl_function(699); return; } ((void (WINAPI *)(GLenum, GLint))g_gl_functions[699])(a0, a1); }
static MAC void call_glPointParameteriNV(GLenum a0, GLint a1) { if (!g_gl_functions[700]) { report_missing_gl_function(700); return; } ((void (WINAPI *)(GLenum, GLint))g_gl_functions[700])(a0, a1); }
static MAC void call_glPointParameteriv(GLenum a0, const void * a1) { if (!g_gl_functions[701]) { report_missing_gl_function(701); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[701])(a0, a1); }
static MAC void call_glPointParameterivNV(GLenum a0, const void * a1) { if (!g_gl_functions[702]) { report_missing_gl_function(702); return; } ((void (WINAPI *)(GLenum, const void *))g_gl_functions[702])(a0, a1); }
static MAC void call_glPointSize(GLfloat a0) { if (!g_gl_functions[703]) { report_missing_gl_function(703); return; } ((void (WINAPI *)(GLfloat))g_gl_functions[703])(a0); }
static MAC void call_glPolygonMode(GLenum a0, GLenum a1) { if (!g_gl_functions[704]) { report_missing_gl_function(704); return; } ((void (WINAPI *)(GLenum, GLenum))g_gl_functions[704])(a0, a1); }
static MAC void call_glPolygonOffset(GLfloat a0, GLfloat a1) { if (!g_gl_functions[705]) { report_missing_gl_function(705); return; } ((void (WINAPI *)(GLfloat, GLfloat))g_gl_functions[705])(a0, a1); }
static MAC void call_glPolygonStipple(const void * a0) { if (!g_gl_functions[706]) { report_missing_gl_function(706); return; } ((void (WINAPI *)(const void *))g_gl_functions[706])(a0); }
static MAC void call_glPopAttrib(void) { if (!g_gl_functions[707]) { report_missing_gl_function(707); return; } ((void (WINAPI *)(void))g_gl_functions[707])(); }
static MAC void call_glPopClientAttrib(void) { if (!g_gl_functions[708]) { report_missing_gl_function(708); return; } ((void (WINAPI *)(void))g_gl_functions[708])(); }
static MAC void call_glPopGroupMarkerEXT(void) { if (!g_gl_functions[709]) { report_missing_gl_function(709); return; } ((void (WINAPI *)(void))g_gl_functions[709])(); }
static MAC void call_glPopMatrix(void) { if (!g_gl_functions[710]) { report_missing_gl_function(710); return; } ((void (WINAPI *)(void))g_gl_functions[710])(); }
static MAC void call_glPopName(void) { if (!g_gl_functions[711]) { report_missing_gl_function(711); return; } ((void (WINAPI *)(void))g_gl_functions[711])(); }
static MAC void call_glPrimitiveRestartIndex(GLuint a0) { if (!g_gl_functions[712]) { report_missing_gl_function(712); return; } ((void (WINAPI *)(GLuint))g_gl_functions[712])(a0); }
static MAC void call_glPrioritizeTextures(GLsizei a0, const void * a1, const void * a2) { if (!g_gl_functions[713]) { report_missing_gl_function(713); return; } ((void (WINAPI *)(GLsizei, const void *, const void *))g_gl_functions[713])(a0, a1, a2); }
static MAC void call_glProgramBinary(GLuint a0, GLenum a1, const void * a2, GLsizei a3) { if (!g_gl_functions[714]) { report_missing_gl_function(714); return; } ((void (WINAPI *)(GLuint, GLenum, const void *, GLsizei))g_gl_functions[714])(a0, a1, a2, a3); }
static MAC void call_glProgramEnvParameter4dARB(GLenum a0, GLuint a1, GLdouble a2, GLdouble a3, GLdouble a4, GLdouble a5) { if (!g_gl_functions[715]) { report_missing_gl_function(715); return; } ((void (WINAPI *)(GLenum, GLuint, GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[715])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glProgramEnvParameter4dvARB(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[716]) { report_missing_gl_function(716); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[716])(a0, a1, a2); }
static MAC void call_glProgramEnvParameter4fARB(GLenum a0, GLuint a1, GLfloat a2, GLfloat a3, GLfloat a4, GLfloat a5) { if (!g_gl_functions[717]) { report_missing_gl_function(717); return; } ((void (WINAPI *)(GLenum, GLuint, GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[717])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glProgramEnvParameter4fvARB(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[718]) { report_missing_gl_function(718); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[718])(a0, a1, a2); }
static MAC void call_glProgramEnvParameters4fvEXT(GLenum a0, GLuint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[719]) { report_missing_gl_function(719); return; } ((void (WINAPI *)(GLenum, GLuint, GLsizei, const void *))g_gl_functions[719])(a0, a1, a2, a3); }
static MAC void call_glProgramLocalParameter4dARB(GLenum a0, GLuint a1, GLdouble a2, GLdouble a3, GLdouble a4, GLdouble a5) { if (!g_gl_functions[720]) { report_missing_gl_function(720); return; } ((void (WINAPI *)(GLenum, GLuint, GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[720])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glProgramLocalParameter4dvARB(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[721]) { report_missing_gl_function(721); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[721])(a0, a1, a2); }
static MAC void call_glProgramLocalParameter4fARB(GLenum a0, GLuint a1, GLfloat a2, GLfloat a3, GLfloat a4, GLfloat a5) { if (!g_gl_functions[722]) { report_missing_gl_function(722); return; } ((void (WINAPI *)(GLenum, GLuint, GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[722])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glProgramLocalParameter4fvARB(GLenum a0, GLuint a1, const void * a2) { if (!g_gl_functions[723]) { report_missing_gl_function(723); return; } ((void (WINAPI *)(GLenum, GLuint, const void *))g_gl_functions[723])(a0, a1, a2); }
static MAC void call_glProgramLocalParameters4fvEXT(GLenum a0, GLuint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[724]) { report_missing_gl_function(724); return; } ((void (WINAPI *)(GLenum, GLuint, GLsizei, const void *))g_gl_functions[724])(a0, a1, a2, a3); }
static MAC void call_glProgramParameteri(GLuint a0, GLenum a1, GLint a2) { if (!g_gl_functions[725]) { report_missing_gl_function(725); return; } ((void (WINAPI *)(GLuint, GLenum, GLint))g_gl_functions[725])(a0, a1, a2); }
static MAC void call_glProgramParameteriEXT(GLuint a0, GLenum a1, GLint a2) { if (!g_gl_functions[726]) { report_missing_gl_function(726); return; } ((void (WINAPI *)(GLuint, GLenum, GLint))g_gl_functions[726])(a0, a1, a2); }
static MAC void call_glProgramStringARB(GLenum a0, GLenum a1, GLsizei a2, const void * a3) { if (!g_gl_functions[727]) { report_missing_gl_function(727); return; } ((void (WINAPI *)(GLenum, GLenum, GLsizei, const void *))g_gl_functions[727])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform1d(GLuint a0, GLint a1, GLdouble a2) { if (!g_gl_functions[728]) { report_missing_gl_function(728); return; } ((void (WINAPI *)(GLuint, GLint, GLdouble))g_gl_functions[728])(a0, a1, a2); }
static MAC void call_glProgramUniform1dv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[729]) { report_missing_gl_function(729); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[729])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform1f(GLuint a0, GLint a1, GLfloat a2) { if (!g_gl_functions[730]) { report_missing_gl_function(730); return; } ((void (WINAPI *)(GLuint, GLint, GLfloat))g_gl_functions[730])(a0, a1, a2); }
static MAC void call_glProgramUniform1fv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[731]) { report_missing_gl_function(731); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[731])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform1i(GLuint a0, GLint a1, GLint a2) { if (!g_gl_functions[732]) { report_missing_gl_function(732); return; } ((void (WINAPI *)(GLuint, GLint, GLint))g_gl_functions[732])(a0, a1, a2); }
static MAC void call_glProgramUniform1iv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[733]) { report_missing_gl_function(733); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[733])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform1ui(GLuint a0, GLint a1, GLuint a2) { if (!g_gl_functions[734]) { report_missing_gl_function(734); return; } ((void (WINAPI *)(GLuint, GLint, GLuint))g_gl_functions[734])(a0, a1, a2); }
static MAC void call_glProgramUniform1uiv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[735]) { report_missing_gl_function(735); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[735])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform2d(GLuint a0, GLint a1, GLdouble a2, GLdouble a3) { if (!g_gl_functions[736]) { report_missing_gl_function(736); return; } ((void (WINAPI *)(GLuint, GLint, GLdouble, GLdouble))g_gl_functions[736])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform2dv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[737]) { report_missing_gl_function(737); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[737])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform2f(GLuint a0, GLint a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[738]) { report_missing_gl_function(738); return; } ((void (WINAPI *)(GLuint, GLint, GLfloat, GLfloat))g_gl_functions[738])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform2fv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[739]) { report_missing_gl_function(739); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[739])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform2i(GLuint a0, GLint a1, GLint a2, GLint a3) { if (!g_gl_functions[740]) { report_missing_gl_function(740); return; } ((void (WINAPI *)(GLuint, GLint, GLint, GLint))g_gl_functions[740])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform2iv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[741]) { report_missing_gl_function(741); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[741])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform2ui(GLuint a0, GLint a1, GLuint a2, GLuint a3) { if (!g_gl_functions[742]) { report_missing_gl_function(742); return; } ((void (WINAPI *)(GLuint, GLint, GLuint, GLuint))g_gl_functions[742])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform2uiv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[743]) { report_missing_gl_function(743); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[743])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform3d(GLuint a0, GLint a1, GLdouble a2, GLdouble a3, GLdouble a4) { if (!g_gl_functions[744]) { report_missing_gl_function(744); return; } ((void (WINAPI *)(GLuint, GLint, GLdouble, GLdouble, GLdouble))g_gl_functions[744])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniform3dv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[745]) { report_missing_gl_function(745); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[745])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform3f(GLuint a0, GLint a1, GLfloat a2, GLfloat a3, GLfloat a4) { if (!g_gl_functions[746]) { report_missing_gl_function(746); return; } ((void (WINAPI *)(GLuint, GLint, GLfloat, GLfloat, GLfloat))g_gl_functions[746])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniform3fv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[747]) { report_missing_gl_function(747); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[747])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform3i(GLuint a0, GLint a1, GLint a2, GLint a3, GLint a4) { if (!g_gl_functions[748]) { report_missing_gl_function(748); return; } ((void (WINAPI *)(GLuint, GLint, GLint, GLint, GLint))g_gl_functions[748])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniform3iv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[749]) { report_missing_gl_function(749); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[749])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform3ui(GLuint a0, GLint a1, GLuint a2, GLuint a3, GLuint a4) { if (!g_gl_functions[750]) { report_missing_gl_function(750); return; } ((void (WINAPI *)(GLuint, GLint, GLuint, GLuint, GLuint))g_gl_functions[750])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniform3uiv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[751]) { report_missing_gl_function(751); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[751])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform4d(GLuint a0, GLint a1, GLdouble a2, GLdouble a3, GLdouble a4, GLdouble a5) { if (!g_gl_functions[752]) { report_missing_gl_function(752); return; } ((void (WINAPI *)(GLuint, GLint, GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[752])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glProgramUniform4dv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[753]) { report_missing_gl_function(753); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[753])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform4f(GLuint a0, GLint a1, GLfloat a2, GLfloat a3, GLfloat a4, GLfloat a5) { if (!g_gl_functions[754]) { report_missing_gl_function(754); return; } ((void (WINAPI *)(GLuint, GLint, GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[754])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glProgramUniform4fv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[755]) { report_missing_gl_function(755); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[755])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform4i(GLuint a0, GLint a1, GLint a2, GLint a3, GLint a4, GLint a5) { if (!g_gl_functions[756]) { report_missing_gl_function(756); return; } ((void (WINAPI *)(GLuint, GLint, GLint, GLint, GLint, GLint))g_gl_functions[756])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glProgramUniform4iv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[757]) { report_missing_gl_function(757); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[757])(a0, a1, a2, a3); }
static MAC void call_glProgramUniform4ui(GLuint a0, GLint a1, GLuint a2, GLuint a3, GLuint a4, GLuint a5) { if (!g_gl_functions[758]) { report_missing_gl_function(758); return; } ((void (WINAPI *)(GLuint, GLint, GLuint, GLuint, GLuint, GLuint))g_gl_functions[758])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glProgramUniform4uiv(GLuint a0, GLint a1, GLsizei a2, const void * a3) { if (!g_gl_functions[759]) { report_missing_gl_function(759); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, const void *))g_gl_functions[759])(a0, a1, a2, a3); }
static MAC void call_glProgramUniformMatrix2dv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[760]) { report_missing_gl_function(760); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[760])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix2fv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[761]) { report_missing_gl_function(761); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[761])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix2x3dv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[762]) { report_missing_gl_function(762); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[762])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix2x3fv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[763]) { report_missing_gl_function(763); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[763])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix2x4dv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[764]) { report_missing_gl_function(764); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[764])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix2x4fv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[765]) { report_missing_gl_function(765); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[765])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix3dv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[766]) { report_missing_gl_function(766); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[766])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix3fv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[767]) { report_missing_gl_function(767); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[767])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix3x2dv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[768]) { report_missing_gl_function(768); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[768])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix3x2fv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[769]) { report_missing_gl_function(769); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[769])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix3x4dv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[770]) { report_missing_gl_function(770); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[770])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix3x4fv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[771]) { report_missing_gl_function(771); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[771])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix4dv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[772]) { report_missing_gl_function(772); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[772])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix4fv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[773]) { report_missing_gl_function(773); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[773])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix4x2dv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[774]) { report_missing_gl_function(774); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[774])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix4x2fv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[775]) { report_missing_gl_function(775); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[775])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix4x3dv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[776]) { report_missing_gl_function(776); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[776])(a0, a1, a2, a3, a4); }
static MAC void call_glProgramUniformMatrix4x3fv(GLuint a0, GLint a1, GLsizei a2, GLboolean a3, const void * a4) { if (!g_gl_functions[777]) { report_missing_gl_function(777); return; } ((void (WINAPI *)(GLuint, GLint, GLsizei, GLboolean, const void *))g_gl_functions[777])(a0, a1, a2, a3, a4); }
static MAC void call_glProvokingVertex(GLenum a0) { if (!g_gl_functions[778]) { report_missing_gl_function(778); return; } ((void (WINAPI *)(GLenum))g_gl_functions[778])(a0); }
static MAC void call_glProvokingVertexEXT(GLenum a0) { if (!g_gl_functions[779]) { report_missing_gl_function(779); return; } ((void (WINAPI *)(GLenum))g_gl_functions[779])(a0); }
static MAC void call_glPushAttrib(GLbitfield a0) { if (!g_gl_functions[780]) { report_missing_gl_function(780); return; } ((void (WINAPI *)(GLbitfield))g_gl_functions[780])(a0); }
static MAC void call_glPushClientAttrib(GLbitfield a0) { if (!g_gl_functions[781]) { report_missing_gl_function(781); return; } ((void (WINAPI *)(GLbitfield))g_gl_functions[781])(a0); }
static MAC void call_glPushGroupMarkerEXT(GLsizei a0, const void * a1) { if (!g_gl_functions[782]) { report_missing_gl_function(782); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[782])(a0, a1); }
static MAC void call_glPushMatrix(void) { if (!g_gl_functions[783]) { report_missing_gl_function(783); return; } ((void (WINAPI *)(void))g_gl_functions[783])(); }
static MAC void call_glPushName(GLuint a0) { if (!g_gl_functions[784]) { report_missing_gl_function(784); return; } ((void (WINAPI *)(GLuint))g_gl_functions[784])(a0); }
static MAC void call_glQueryCounter(GLuint a0, GLenum a1) { if (!g_gl_functions[785]) { report_missing_gl_function(785); return; } ((void (WINAPI *)(GLuint, GLenum))g_gl_functions[785])(a0, a1); }
static MAC void call_glRasterPos2d(GLdouble a0, GLdouble a1) { if (!g_gl_functions[786]) { report_missing_gl_function(786); return; } ((void (WINAPI *)(GLdouble, GLdouble))g_gl_functions[786])(a0, a1); }
static MAC void call_glRasterPos2dv(const void * a0) { if (!g_gl_functions[787]) { report_missing_gl_function(787); return; } ((void (WINAPI *)(const void *))g_gl_functions[787])(a0); }
static MAC void call_glRasterPos2f(GLfloat a0, GLfloat a1) { if (!g_gl_functions[788]) { report_missing_gl_function(788); return; } ((void (WINAPI *)(GLfloat, GLfloat))g_gl_functions[788])(a0, a1); }
static MAC void call_glRasterPos2fv(const void * a0) { if (!g_gl_functions[789]) { report_missing_gl_function(789); return; } ((void (WINAPI *)(const void *))g_gl_functions[789])(a0); }
static MAC void call_glRasterPos2i(GLint a0, GLint a1) { if (!g_gl_functions[790]) { report_missing_gl_function(790); return; } ((void (WINAPI *)(GLint, GLint))g_gl_functions[790])(a0, a1); }
static MAC void call_glRasterPos2iv(const void * a0) { if (!g_gl_functions[791]) { report_missing_gl_function(791); return; } ((void (WINAPI *)(const void *))g_gl_functions[791])(a0); }
static MAC void call_glRasterPos2s(GLshort a0, GLshort a1) { if (!g_gl_functions[792]) { report_missing_gl_function(792); return; } ((void (WINAPI *)(GLshort, GLshort))g_gl_functions[792])(a0, a1); }
static MAC void call_glRasterPos2sv(const void * a0) { if (!g_gl_functions[793]) { report_missing_gl_function(793); return; } ((void (WINAPI *)(const void *))g_gl_functions[793])(a0); }
static MAC void call_glRasterPos3d(GLdouble a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[794]) { report_missing_gl_function(794); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble))g_gl_functions[794])(a0, a1, a2); }
static MAC void call_glRasterPos3dv(const void * a0) { if (!g_gl_functions[795]) { report_missing_gl_function(795); return; } ((void (WINAPI *)(const void *))g_gl_functions[795])(a0); }
static MAC void call_glRasterPos3f(GLfloat a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[796]) { report_missing_gl_function(796); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat))g_gl_functions[796])(a0, a1, a2); }
static MAC void call_glRasterPos3fv(const void * a0) { if (!g_gl_functions[797]) { report_missing_gl_function(797); return; } ((void (WINAPI *)(const void *))g_gl_functions[797])(a0); }
static MAC void call_glRasterPos3i(GLint a0, GLint a1, GLint a2) { if (!g_gl_functions[798]) { report_missing_gl_function(798); return; } ((void (WINAPI *)(GLint, GLint, GLint))g_gl_functions[798])(a0, a1, a2); }
static MAC void call_glRasterPos3iv(const void * a0) { if (!g_gl_functions[799]) { report_missing_gl_function(799); return; } ((void (WINAPI *)(const void *))g_gl_functions[799])(a0); }
static MAC void call_glRasterPos3s(GLshort a0, GLshort a1, GLshort a2) { if (!g_gl_functions[800]) { report_missing_gl_function(800); return; } ((void (WINAPI *)(GLshort, GLshort, GLshort))g_gl_functions[800])(a0, a1, a2); }
static MAC void call_glRasterPos3sv(const void * a0) { if (!g_gl_functions[801]) { report_missing_gl_function(801); return; } ((void (WINAPI *)(const void *))g_gl_functions[801])(a0); }
static MAC void call_glRasterPos4d(GLdouble a0, GLdouble a1, GLdouble a2, GLdouble a3) { if (!g_gl_functions[802]) { report_missing_gl_function(802); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[802])(a0, a1, a2, a3); }
static MAC void call_glRasterPos4dv(const void * a0) { if (!g_gl_functions[803]) { report_missing_gl_function(803); return; } ((void (WINAPI *)(const void *))g_gl_functions[803])(a0); }
static MAC void call_glRasterPos4f(GLfloat a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[804]) { report_missing_gl_function(804); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[804])(a0, a1, a2, a3); }
static MAC void call_glRasterPos4fv(const void * a0) { if (!g_gl_functions[805]) { report_missing_gl_function(805); return; } ((void (WINAPI *)(const void *))g_gl_functions[805])(a0); }
static MAC void call_glRasterPos4i(GLint a0, GLint a1, GLint a2, GLint a3) { if (!g_gl_functions[806]) { report_missing_gl_function(806); return; } ((void (WINAPI *)(GLint, GLint, GLint, GLint))g_gl_functions[806])(a0, a1, a2, a3); }
static MAC void call_glRasterPos4iv(const void * a0) { if (!g_gl_functions[807]) { report_missing_gl_function(807); return; } ((void (WINAPI *)(const void *))g_gl_functions[807])(a0); }
static MAC void call_glRasterPos4s(GLshort a0, GLshort a1, GLshort a2, GLshort a3) { if (!g_gl_functions[808]) { report_missing_gl_function(808); return; } ((void (WINAPI *)(GLshort, GLshort, GLshort, GLshort))g_gl_functions[808])(a0, a1, a2, a3); }
static MAC void call_glRasterPos4sv(const void * a0) { if (!g_gl_functions[809]) { report_missing_gl_function(809); return; } ((void (WINAPI *)(const void *))g_gl_functions[809])(a0); }
static MAC void call_glReadBuffer(GLenum a0) { if (!g_gl_functions[810]) { report_missing_gl_function(810); return; } ((void (WINAPI *)(GLenum))g_gl_functions[810])(a0); }
static MAC void call_glReadPixels(GLint a0, GLint a1, GLsizei a2, GLsizei a3, GLenum a4, GLenum a5, const void * a6) { if (!g_gl_functions[811]) { report_missing_gl_function(811); return; } ((void (WINAPI *)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void *))g_gl_functions[811])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glRectd(GLdouble a0, GLdouble a1, GLdouble a2, GLdouble a3) { if (!g_gl_functions[812]) { report_missing_gl_function(812); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[812])(a0, a1, a2, a3); }
static MAC void call_glRectdv(const void * a0, const void * a1) { if (!g_gl_functions[813]) { report_missing_gl_function(813); return; } ((void (WINAPI *)(const void *, const void *))g_gl_functions[813])(a0, a1); }
static MAC void call_glRectf(GLfloat a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[814]) { report_missing_gl_function(814); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[814])(a0, a1, a2, a3); }
static MAC void call_glRectfv(const void * a0, const void * a1) { if (!g_gl_functions[815]) { report_missing_gl_function(815); return; } ((void (WINAPI *)(const void *, const void *))g_gl_functions[815])(a0, a1); }
static MAC void call_glRecti(GLint a0, GLint a1, GLint a2, GLint a3) { if (!g_gl_functions[816]) { report_missing_gl_function(816); return; } ((void (WINAPI *)(GLint, GLint, GLint, GLint))g_gl_functions[816])(a0, a1, a2, a3); }
static MAC void call_glRectiv(const void * a0, const void * a1) { if (!g_gl_functions[817]) { report_missing_gl_function(817); return; } ((void (WINAPI *)(const void *, const void *))g_gl_functions[817])(a0, a1); }
static MAC void call_glRects(GLshort a0, GLshort a1, GLshort a2, GLshort a3) { if (!g_gl_functions[818]) { report_missing_gl_function(818); return; } ((void (WINAPI *)(GLshort, GLshort, GLshort, GLshort))g_gl_functions[818])(a0, a1, a2, a3); }
static MAC void call_glRectsv(const void * a0, const void * a1) { if (!g_gl_functions[819]) { report_missing_gl_function(819); return; } ((void (WINAPI *)(const void *, const void *))g_gl_functions[819])(a0, a1); }
static MAC void call_glReleaseShaderCompiler(void) { if (!g_gl_functions[820]) { report_missing_gl_function(820); return; } ((void (WINAPI *)(void))g_gl_functions[820])(); }
static MAC GLint call_glRenderMode(GLenum a0) { if (!g_gl_functions[821]) { report_missing_gl_function(821); return 0; } return ((GLint (WINAPI *)(GLenum))g_gl_functions[821])(a0); }
static MAC void call_glRenderbufferStorage(GLenum a0, GLenum a1, GLsizei a2, GLsizei a3) { if (!g_gl_functions[822]) { report_missing_gl_function(822); return; } ((void (WINAPI *)(GLenum, GLenum, GLsizei, GLsizei))g_gl_functions[822])(a0, a1, a2, a3); }
static MAC void call_glRenderbufferStorageEXT(GLenum a0, GLenum a1, GLsizei a2, GLsizei a3) { if (!g_gl_functions[823]) { report_missing_gl_function(823); return; } ((void (WINAPI *)(GLenum, GLenum, GLsizei, GLsizei))g_gl_functions[823])(a0, a1, a2, a3); }
static MAC void call_glRenderbufferStorageMultisample(GLenum a0, GLsizei a1, GLenum a2, GLsizei a3, GLsizei a4) { if (!g_gl_functions[824]) { report_missing_gl_function(824); return; } ((void (WINAPI *)(GLenum, GLsizei, GLenum, GLsizei, GLsizei))g_gl_functions[824])(a0, a1, a2, a3, a4); }
static MAC void call_glRenderbufferStorageMultisampleEXT(GLenum a0, GLsizei a1, GLenum a2, GLsizei a3, GLsizei a4) { if (!g_gl_functions[825]) { report_missing_gl_function(825); return; } ((void (WINAPI *)(GLenum, GLsizei, GLenum, GLsizei, GLsizei))g_gl_functions[825])(a0, a1, a2, a3, a4); }
static MAC void call_glResetHistogram(GLenum a0) { if (!g_gl_functions[826]) { report_missing_gl_function(826); return; } ((void (WINAPI *)(GLenum))g_gl_functions[826])(a0); }
static MAC void call_glResetMinmax(GLenum a0) { if (!g_gl_functions[827]) { report_missing_gl_function(827); return; } ((void (WINAPI *)(GLenum))g_gl_functions[827])(a0); }
static MAC void call_glResumeTransformFeedback(void) { if (!g_gl_functions[828]) { report_missing_gl_function(828); return; } ((void (WINAPI *)(void))g_gl_functions[828])(); }
static MAC void call_glRotated(GLdouble a0, GLdouble a1, GLdouble a2, GLdouble a3) { if (!g_gl_functions[829]) { report_missing_gl_function(829); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[829])(a0, a1, a2, a3); }
static MAC void call_glRotatef(GLfloat a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[830]) { report_missing_gl_function(830); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[830])(a0, a1, a2, a3); }
static MAC void call_glSampleCoverage(GLfloat a0, GLboolean a1) { if (!g_gl_functions[831]) { report_missing_gl_function(831); return; } ((void (WINAPI *)(GLfloat, GLboolean))g_gl_functions[831])(a0, a1); }
static MAC void call_glSampleCoverageARB(GLfloat a0, GLboolean a1) { if (!g_gl_functions[832]) { report_missing_gl_function(832); return; } ((void (WINAPI *)(GLfloat, GLboolean))g_gl_functions[832])(a0, a1); }
static MAC void call_glSampleMaski(GLuint a0, GLbitfield a1) { if (!g_gl_functions[833]) { report_missing_gl_function(833); return; } ((void (WINAPI *)(GLuint, GLbitfield))g_gl_functions[833])(a0, a1); }
static MAC void call_glSamplerParameterIiv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[834]) { report_missing_gl_function(834); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[834])(a0, a1, a2); }
static MAC void call_glSamplerParameterIuiv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[835]) { report_missing_gl_function(835); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[835])(a0, a1, a2); }
static MAC void call_glSamplerParameterf(GLuint a0, GLenum a1, GLfloat a2) { if (!g_gl_functions[836]) { report_missing_gl_function(836); return; } ((void (WINAPI *)(GLuint, GLenum, GLfloat))g_gl_functions[836])(a0, a1, a2); }
static MAC void call_glSamplerParameterfv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[837]) { report_missing_gl_function(837); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[837])(a0, a1, a2); }
static MAC void call_glSamplerParameteri(GLuint a0, GLenum a1, GLint a2) { if (!g_gl_functions[838]) { report_missing_gl_function(838); return; } ((void (WINAPI *)(GLuint, GLenum, GLint))g_gl_functions[838])(a0, a1, a2); }
static MAC void call_glSamplerParameteriv(GLuint a0, GLenum a1, const void * a2) { if (!g_gl_functions[839]) { report_missing_gl_function(839); return; } ((void (WINAPI *)(GLuint, GLenum, const void *))g_gl_functions[839])(a0, a1, a2); }
static MAC void call_glScaled(GLdouble a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[840]) { report_missing_gl_function(840); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble))g_gl_functions[840])(a0, a1, a2); }
static MAC void call_glScalef(GLfloat a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[841]) { report_missing_gl_function(841); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat))g_gl_functions[841])(a0, a1, a2); }
static MAC void call_glScissor(GLint a0, GLint a1, GLsizei a2, GLsizei a3) { if (!g_gl_functions[842]) { report_missing_gl_function(842); return; } ((void (WINAPI *)(GLint, GLint, GLsizei, GLsizei))g_gl_functions[842])(a0, a1, a2, a3); }
static MAC void call_glScissorArrayv(GLuint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[843]) { report_missing_gl_function(843); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *))g_gl_functions[843])(a0, a1, a2); }
static MAC void call_glScissorIndexed(GLuint a0, GLint a1, GLint a2, GLsizei a3, GLsizei a4) { if (!g_gl_functions[844]) { report_missing_gl_function(844); return; } ((void (WINAPI *)(GLuint, GLint, GLint, GLsizei, GLsizei))g_gl_functions[844])(a0, a1, a2, a3, a4); }
static MAC void call_glScissorIndexedv(GLuint a0, const void * a1) { if (!g_gl_functions[845]) { report_missing_gl_function(845); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[845])(a0, a1); }
static MAC void call_glSecondaryColor3b(GLbyte a0, GLbyte a1, GLbyte a2) { if (!g_gl_functions[846]) { report_missing_gl_function(846); return; } ((void (WINAPI *)(GLbyte, GLbyte, GLbyte))g_gl_functions[846])(a0, a1, a2); }
static MAC void call_glSecondaryColor3bEXT(GLbyte a0, GLbyte a1, GLbyte a2) { if (!g_gl_functions[847]) { report_missing_gl_function(847); return; } ((void (WINAPI *)(GLbyte, GLbyte, GLbyte))g_gl_functions[847])(a0, a1, a2); }
static MAC void call_glSecondaryColor3bv(const void * a0) { if (!g_gl_functions[848]) { report_missing_gl_function(848); return; } ((void (WINAPI *)(const void *))g_gl_functions[848])(a0); }
static MAC void call_glSecondaryColor3bvEXT(const void * a0) { if (!g_gl_functions[849]) { report_missing_gl_function(849); return; } ((void (WINAPI *)(const void *))g_gl_functions[849])(a0); }
static MAC void call_glSecondaryColor3d(GLdouble a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[850]) { report_missing_gl_function(850); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble))g_gl_functions[850])(a0, a1, a2); }
static MAC void call_glSecondaryColor3dEXT(GLdouble a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[851]) { report_missing_gl_function(851); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble))g_gl_functions[851])(a0, a1, a2); }
static MAC void call_glSecondaryColor3dv(const void * a0) { if (!g_gl_functions[852]) { report_missing_gl_function(852); return; } ((void (WINAPI *)(const void *))g_gl_functions[852])(a0); }
static MAC void call_glSecondaryColor3dvEXT(const void * a0) { if (!g_gl_functions[853]) { report_missing_gl_function(853); return; } ((void (WINAPI *)(const void *))g_gl_functions[853])(a0); }
static MAC void call_glSecondaryColor3f(GLfloat a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[854]) { report_missing_gl_function(854); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat))g_gl_functions[854])(a0, a1, a2); }
static MAC void call_glSecondaryColor3fEXT(GLfloat a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[855]) { report_missing_gl_function(855); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat))g_gl_functions[855])(a0, a1, a2); }
static MAC void call_glSecondaryColor3fv(const void * a0) { if (!g_gl_functions[856]) { report_missing_gl_function(856); return; } ((void (WINAPI *)(const void *))g_gl_functions[856])(a0); }
static MAC void call_glSecondaryColor3fvEXT(const void * a0) { if (!g_gl_functions[857]) { report_missing_gl_function(857); return; } ((void (WINAPI *)(const void *))g_gl_functions[857])(a0); }
static MAC void call_glSecondaryColor3i(GLint a0, GLint a1, GLint a2) { if (!g_gl_functions[858]) { report_missing_gl_function(858); return; } ((void (WINAPI *)(GLint, GLint, GLint))g_gl_functions[858])(a0, a1, a2); }
static MAC void call_glSecondaryColor3iEXT(GLint a0, GLint a1, GLint a2) { if (!g_gl_functions[859]) { report_missing_gl_function(859); return; } ((void (WINAPI *)(GLint, GLint, GLint))g_gl_functions[859])(a0, a1, a2); }
static MAC void call_glSecondaryColor3iv(const void * a0) { if (!g_gl_functions[860]) { report_missing_gl_function(860); return; } ((void (WINAPI *)(const void *))g_gl_functions[860])(a0); }
static MAC void call_glSecondaryColor3ivEXT(const void * a0) { if (!g_gl_functions[861]) { report_missing_gl_function(861); return; } ((void (WINAPI *)(const void *))g_gl_functions[861])(a0); }
static MAC void call_glSecondaryColor3s(GLshort a0, GLshort a1, GLshort a2) { if (!g_gl_functions[862]) { report_missing_gl_function(862); return; } ((void (WINAPI *)(GLshort, GLshort, GLshort))g_gl_functions[862])(a0, a1, a2); }
static MAC void call_glSecondaryColor3sEXT(GLshort a0, GLshort a1, GLshort a2) { if (!g_gl_functions[863]) { report_missing_gl_function(863); return; } ((void (WINAPI *)(GLshort, GLshort, GLshort))g_gl_functions[863])(a0, a1, a2); }
static MAC void call_glSecondaryColor3sv(const void * a0) { if (!g_gl_functions[864]) { report_missing_gl_function(864); return; } ((void (WINAPI *)(const void *))g_gl_functions[864])(a0); }
static MAC void call_glSecondaryColor3svEXT(const void * a0) { if (!g_gl_functions[865]) { report_missing_gl_function(865); return; } ((void (WINAPI *)(const void *))g_gl_functions[865])(a0); }
static MAC void call_glSecondaryColor3ub(GLubyte a0, GLubyte a1, GLubyte a2) { if (!g_gl_functions[866]) { report_missing_gl_function(866); return; } ((void (WINAPI *)(GLubyte, GLubyte, GLubyte))g_gl_functions[866])(a0, a1, a2); }
static MAC void call_glSecondaryColor3ubEXT(GLubyte a0, GLubyte a1, GLubyte a2) { if (!g_gl_functions[867]) { report_missing_gl_function(867); return; } ((void (WINAPI *)(GLubyte, GLubyte, GLubyte))g_gl_functions[867])(a0, a1, a2); }
static MAC void call_glSecondaryColor3ubv(const void * a0) { if (!g_gl_functions[868]) { report_missing_gl_function(868); return; } ((void (WINAPI *)(const void *))g_gl_functions[868])(a0); }
static MAC void call_glSecondaryColor3ubvEXT(const void * a0) { if (!g_gl_functions[869]) { report_missing_gl_function(869); return; } ((void (WINAPI *)(const void *))g_gl_functions[869])(a0); }
static MAC void call_glSecondaryColor3ui(GLuint a0, GLuint a1, GLuint a2) { if (!g_gl_functions[870]) { report_missing_gl_function(870); return; } ((void (WINAPI *)(GLuint, GLuint, GLuint))g_gl_functions[870])(a0, a1, a2); }
static MAC void call_glSecondaryColor3uiEXT(GLuint a0, GLuint a1, GLuint a2) { if (!g_gl_functions[871]) { report_missing_gl_function(871); return; } ((void (WINAPI *)(GLuint, GLuint, GLuint))g_gl_functions[871])(a0, a1, a2); }
static MAC void call_glSecondaryColor3uiv(const void * a0) { if (!g_gl_functions[872]) { report_missing_gl_function(872); return; } ((void (WINAPI *)(const void *))g_gl_functions[872])(a0); }
static MAC void call_glSecondaryColor3uivEXT(const void * a0) { if (!g_gl_functions[873]) { report_missing_gl_function(873); return; } ((void (WINAPI *)(const void *))g_gl_functions[873])(a0); }
static MAC void call_glSecondaryColor3us(GLushort a0, GLushort a1, GLushort a2) { if (!g_gl_functions[874]) { report_missing_gl_function(874); return; } ((void (WINAPI *)(GLushort, GLushort, GLushort))g_gl_functions[874])(a0, a1, a2); }
static MAC void call_glSecondaryColor3usEXT(GLushort a0, GLushort a1, GLushort a2) { if (!g_gl_functions[875]) { report_missing_gl_function(875); return; } ((void (WINAPI *)(GLushort, GLushort, GLushort))g_gl_functions[875])(a0, a1, a2); }
static MAC void call_glSecondaryColor3usv(const void * a0) { if (!g_gl_functions[876]) { report_missing_gl_function(876); return; } ((void (WINAPI *)(const void *))g_gl_functions[876])(a0); }
static MAC void call_glSecondaryColor3usvEXT(const void * a0) { if (!g_gl_functions[877]) { report_missing_gl_function(877); return; } ((void (WINAPI *)(const void *))g_gl_functions[877])(a0); }
static MAC void call_glSecondaryColorPointer(GLint a0, GLenum a1, GLsizei a2, const void * a3) { if (!g_gl_functions[878]) { report_missing_gl_function(878); return; } ((void (WINAPI *)(GLint, GLenum, GLsizei, const void *))g_gl_functions[878])(a0, a1, a2, a3); }
static MAC void call_glSecondaryColorPointerEXT(GLint a0, GLenum a1, GLsizei a2, const void * a3) { if (!g_gl_functions[879]) { report_missing_gl_function(879); return; } ((void (WINAPI *)(GLint, GLenum, GLsizei, const void *))g_gl_functions[879])(a0, a1, a2, a3); }
static MAC void call_glSelectBuffer(GLsizei a0, const void * a1) { if (!g_gl_functions[880]) { report_missing_gl_function(880); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[880])(a0, a1); }
static MAC void call_glSeparableFilter2D(GLenum a0, GLenum a1, GLsizei a2, GLsizei a3, GLenum a4, GLenum a5, const void * a6, const void * a7) { if (!g_gl_functions[881]) { report_missing_gl_function(881); return; } ((void (WINAPI *)(GLenum, GLenum, GLsizei, GLsizei, GLenum, GLenum, const void *, const void *))g_gl_functions[881])(a0, a1, a2, a3, a4, a5, a6, a7); }
static MAC void call_glSetFenceAPPLE(GLuint a0) { if (!g_gl_functions[882]) { report_missing_gl_function(882); return; } ((void (WINAPI *)(GLuint))g_gl_functions[882])(a0); }
static MAC void call_glShadeModel(GLenum a0) { if (!g_gl_functions[883]) { report_missing_gl_function(883); return; } ((void (WINAPI *)(GLenum))g_gl_functions[883])(a0); }
static MAC void call_glShaderBinary(GLsizei a0, const void * a1, GLenum a2, const void * a3, GLsizei a4) { if (!g_gl_functions[884]) { report_missing_gl_function(884); return; } ((void (WINAPI *)(GLsizei, const void *, GLenum, const void *, GLsizei))g_gl_functions[884])(a0, a1, a2, a3, a4); }
static MAC void call_glShaderSource(GLuint a0, GLsizei a1, const void * a2, const void * a3) { if (!g_gl_functions[885]) { report_missing_gl_function(885); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *, const void *))g_gl_functions[885])(a0, a1, a2, a3); }
static MAC void call_glShaderSourceARB(GLhandleARB a0, GLsizei a1, const void * a2, const void * a3) { if (!g_gl_functions[886]) { report_missing_gl_function(886); return; } ((void (WINAPI *)(GLhandleARB, GLsizei, const void *, const void *))g_gl_functions[886])(a0, a1, a2, a3); }
static MAC void call_glStencilFunc(GLenum a0, GLint a1, GLuint a2) { if (!g_gl_functions[887]) { report_missing_gl_function(887); return; } ((void (WINAPI *)(GLenum, GLint, GLuint))g_gl_functions[887])(a0, a1, a2); }
static MAC void call_glStencilFuncSeparate(GLenum a0, GLenum a1, GLint a2, GLuint a3) { if (!g_gl_functions[888]) { report_missing_gl_function(888); return; } ((void (WINAPI *)(GLenum, GLenum, GLint, GLuint))g_gl_functions[888])(a0, a1, a2, a3); }
static MAC void call_glStencilFuncSeparateATI(GLenum a0, GLenum a1, GLint a2, GLuint a3) { if (!g_gl_functions[889]) { report_missing_gl_function(889); return; } ((void (WINAPI *)(GLenum, GLenum, GLint, GLuint))g_gl_functions[889])(a0, a1, a2, a3); }
static MAC void call_glStencilMask(GLuint a0) { if (!g_gl_functions[890]) { report_missing_gl_function(890); return; } ((void (WINAPI *)(GLuint))g_gl_functions[890])(a0); }
static MAC void call_glStencilMaskSeparate(GLenum a0, GLuint a1) { if (!g_gl_functions[891]) { report_missing_gl_function(891); return; } ((void (WINAPI *)(GLenum, GLuint))g_gl_functions[891])(a0, a1); }
static MAC void call_glStencilOp(GLenum a0, GLenum a1, GLenum a2) { if (!g_gl_functions[892]) { report_missing_gl_function(892); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum))g_gl_functions[892])(a0, a1, a2); }
static MAC void call_glStencilOpSeparate(GLenum a0, GLenum a1, GLenum a2, GLenum a3) { if (!g_gl_functions[893]) { report_missing_gl_function(893); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLenum))g_gl_functions[893])(a0, a1, a2, a3); }
static MAC void call_glStencilOpSeparateATI(GLenum a0, GLenum a1, GLenum a2, GLenum a3) { if (!g_gl_functions[894]) { report_missing_gl_function(894); return; } ((void (WINAPI *)(GLenum, GLenum, GLenum, GLenum))g_gl_functions[894])(a0, a1, a2, a3); }
static MAC GLboolean call_glTestFenceAPPLE(GLuint a0) { if (!g_gl_functions[895]) { report_missing_gl_function(895); return 0; } return ((GLboolean (WINAPI *)(GLuint))g_gl_functions[895])(a0); }
static MAC GLboolean call_glTestObjectAPPLE(GLenum a0, GLuint a1) { if (!g_gl_functions[896]) { report_missing_gl_function(896); return 0; } return ((GLboolean (WINAPI *)(GLenum, GLuint))g_gl_functions[896])(a0, a1); }
static MAC void call_glTexBuffer(GLenum a0, GLenum a1, GLuint a2) { if (!g_gl_functions[897]) { report_missing_gl_function(897); return; } ((void (WINAPI *)(GLenum, GLenum, GLuint))g_gl_functions[897])(a0, a1, a2); }
static MAC void call_glTexCoord1d(GLdouble a0) { if (!g_gl_functions[898]) { report_missing_gl_function(898); return; } ((void (WINAPI *)(GLdouble))g_gl_functions[898])(a0); }
static MAC void call_glTexCoord1dv(const void * a0) { if (!g_gl_functions[899]) { report_missing_gl_function(899); return; } ((void (WINAPI *)(const void *))g_gl_functions[899])(a0); }
static MAC void call_glTexCoord1f(GLfloat a0) { if (!g_gl_functions[900]) { report_missing_gl_function(900); return; } ((void (WINAPI *)(GLfloat))g_gl_functions[900])(a0); }
static MAC void call_glTexCoord1fv(const void * a0) { if (!g_gl_functions[901]) { report_missing_gl_function(901); return; } ((void (WINAPI *)(const void *))g_gl_functions[901])(a0); }
static MAC void call_glTexCoord1i(GLint a0) { if (!g_gl_functions[902]) { report_missing_gl_function(902); return; } ((void (WINAPI *)(GLint))g_gl_functions[902])(a0); }
static MAC void call_glTexCoord1iv(const void * a0) { if (!g_gl_functions[903]) { report_missing_gl_function(903); return; } ((void (WINAPI *)(const void *))g_gl_functions[903])(a0); }
static MAC void call_glTexCoord1s(GLshort a0) { if (!g_gl_functions[904]) { report_missing_gl_function(904); return; } ((void (WINAPI *)(GLshort))g_gl_functions[904])(a0); }
static MAC void call_glTexCoord1sv(const void * a0) { if (!g_gl_functions[905]) { report_missing_gl_function(905); return; } ((void (WINAPI *)(const void *))g_gl_functions[905])(a0); }
static MAC void call_glTexCoord2d(GLdouble a0, GLdouble a1) { if (!g_gl_functions[906]) { report_missing_gl_function(906); return; } ((void (WINAPI *)(GLdouble, GLdouble))g_gl_functions[906])(a0, a1); }
static MAC void call_glTexCoord2dv(const void * a0) { if (!g_gl_functions[907]) { report_missing_gl_function(907); return; } ((void (WINAPI *)(const void *))g_gl_functions[907])(a0); }
static MAC void call_glTexCoord2f(GLfloat a0, GLfloat a1) { if (!g_gl_functions[908]) { report_missing_gl_function(908); return; } ((void (WINAPI *)(GLfloat, GLfloat))g_gl_functions[908])(a0, a1); }
static MAC void call_glTexCoord2fv(const void * a0) { if (!g_gl_functions[909]) { report_missing_gl_function(909); return; } ((void (WINAPI *)(const void *))g_gl_functions[909])(a0); }
static MAC void call_glTexCoord2i(GLint a0, GLint a1) { if (!g_gl_functions[910]) { report_missing_gl_function(910); return; } ((void (WINAPI *)(GLint, GLint))g_gl_functions[910])(a0, a1); }
static MAC void call_glTexCoord2iv(const void * a0) { if (!g_gl_functions[911]) { report_missing_gl_function(911); return; } ((void (WINAPI *)(const void *))g_gl_functions[911])(a0); }
static MAC void call_glTexCoord2s(GLshort a0, GLshort a1) { if (!g_gl_functions[912]) { report_missing_gl_function(912); return; } ((void (WINAPI *)(GLshort, GLshort))g_gl_functions[912])(a0, a1); }
static MAC void call_glTexCoord2sv(const void * a0) { if (!g_gl_functions[913]) { report_missing_gl_function(913); return; } ((void (WINAPI *)(const void *))g_gl_functions[913])(a0); }
static MAC void call_glTexCoord3d(GLdouble a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[914]) { report_missing_gl_function(914); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble))g_gl_functions[914])(a0, a1, a2); }
static MAC void call_glTexCoord3dv(const void * a0) { if (!g_gl_functions[915]) { report_missing_gl_function(915); return; } ((void (WINAPI *)(const void *))g_gl_functions[915])(a0); }
static MAC void call_glTexCoord3f(GLfloat a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[916]) { report_missing_gl_function(916); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat))g_gl_functions[916])(a0, a1, a2); }
static MAC void call_glTexCoord3fv(const void * a0) { if (!g_gl_functions[917]) { report_missing_gl_function(917); return; } ((void (WINAPI *)(const void *))g_gl_functions[917])(a0); }
static MAC void call_glTexCoord3i(GLint a0, GLint a1, GLint a2) { if (!g_gl_functions[918]) { report_missing_gl_function(918); return; } ((void (WINAPI *)(GLint, GLint, GLint))g_gl_functions[918])(a0, a1, a2); }
static MAC void call_glTexCoord3iv(const void * a0) { if (!g_gl_functions[919]) { report_missing_gl_function(919); return; } ((void (WINAPI *)(const void *))g_gl_functions[919])(a0); }
static MAC void call_glTexCoord3s(GLshort a0, GLshort a1, GLshort a2) { if (!g_gl_functions[920]) { report_missing_gl_function(920); return; } ((void (WINAPI *)(GLshort, GLshort, GLshort))g_gl_functions[920])(a0, a1, a2); }
static MAC void call_glTexCoord3sv(const void * a0) { if (!g_gl_functions[921]) { report_missing_gl_function(921); return; } ((void (WINAPI *)(const void *))g_gl_functions[921])(a0); }
static MAC void call_glTexCoord4d(GLdouble a0, GLdouble a1, GLdouble a2, GLdouble a3) { if (!g_gl_functions[922]) { report_missing_gl_function(922); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[922])(a0, a1, a2, a3); }
static MAC void call_glTexCoord4dv(const void * a0) { if (!g_gl_functions[923]) { report_missing_gl_function(923); return; } ((void (WINAPI *)(const void *))g_gl_functions[923])(a0); }
static MAC void call_glTexCoord4f(GLfloat a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[924]) { report_missing_gl_function(924); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[924])(a0, a1, a2, a3); }
static MAC void call_glTexCoord4fv(const void * a0) { if (!g_gl_functions[925]) { report_missing_gl_function(925); return; } ((void (WINAPI *)(const void *))g_gl_functions[925])(a0); }
static MAC void call_glTexCoord4i(GLint a0, GLint a1, GLint a2, GLint a3) { if (!g_gl_functions[926]) { report_missing_gl_function(926); return; } ((void (WINAPI *)(GLint, GLint, GLint, GLint))g_gl_functions[926])(a0, a1, a2, a3); }
static MAC void call_glTexCoord4iv(const void * a0) { if (!g_gl_functions[927]) { report_missing_gl_function(927); return; } ((void (WINAPI *)(const void *))g_gl_functions[927])(a0); }
static MAC void call_glTexCoord4s(GLshort a0, GLshort a1, GLshort a2, GLshort a3) { if (!g_gl_functions[928]) { report_missing_gl_function(928); return; } ((void (WINAPI *)(GLshort, GLshort, GLshort, GLshort))g_gl_functions[928])(a0, a1, a2, a3); }
static MAC void call_glTexCoord4sv(const void * a0) { if (!g_gl_functions[929]) { report_missing_gl_function(929); return; } ((void (WINAPI *)(const void *))g_gl_functions[929])(a0); }
static MAC void call_glTexCoordPointer(GLint a0, GLenum a1, GLsizei a2, const void * a3) { if (!g_gl_functions[930]) { report_missing_gl_function(930); return; } ((void (WINAPI *)(GLint, GLenum, GLsizei, const void *))g_gl_functions[930])(a0, a1, a2, a3); }
static MAC void call_glTexEnvf(GLenum a0, GLenum a1, GLfloat a2) { if (!g_gl_functions[931]) { report_missing_gl_function(931); return; } ((void (WINAPI *)(GLenum, GLenum, GLfloat))g_gl_functions[931])(a0, a1, a2); }
static MAC void call_glTexEnvfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[932]) { report_missing_gl_function(932); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[932])(a0, a1, a2); }
static MAC void call_glTexEnvi(GLenum a0, GLenum a1, GLint a2) { if (!g_gl_functions[933]) { report_missing_gl_function(933); return; } ((void (WINAPI *)(GLenum, GLenum, GLint))g_gl_functions[933])(a0, a1, a2); }
static MAC void call_glTexEnviv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[934]) { report_missing_gl_function(934); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[934])(a0, a1, a2); }
static MAC void call_glTexGend(GLenum a0, GLenum a1, GLdouble a2) { if (!g_gl_functions[935]) { report_missing_gl_function(935); return; } ((void (WINAPI *)(GLenum, GLenum, GLdouble))g_gl_functions[935])(a0, a1, a2); }
static MAC void call_glTexGendv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[936]) { report_missing_gl_function(936); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[936])(a0, a1, a2); }
static MAC void call_glTexGenf(GLenum a0, GLenum a1, GLfloat a2) { if (!g_gl_functions[937]) { report_missing_gl_function(937); return; } ((void (WINAPI *)(GLenum, GLenum, GLfloat))g_gl_functions[937])(a0, a1, a2); }
static MAC void call_glTexGenfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[938]) { report_missing_gl_function(938); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[938])(a0, a1, a2); }
static MAC void call_glTexGeni(GLenum a0, GLenum a1, GLint a2) { if (!g_gl_functions[939]) { report_missing_gl_function(939); return; } ((void (WINAPI *)(GLenum, GLenum, GLint))g_gl_functions[939])(a0, a1, a2); }
static MAC void call_glTexGeniv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[940]) { report_missing_gl_function(940); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[940])(a0, a1, a2); }
static MAC void call_glTexImage1D(GLenum a0, GLint a1, GLint a2, GLsizei a3, GLint a4, GLenum a5, GLenum a6, const void * a7) { if (!g_gl_functions[941]) { report_missing_gl_function(941); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLsizei, GLint, GLenum, GLenum, const void *))g_gl_functions[941])(a0, a1, a2, a3, a4, a5, a6, a7); }
static MAC void call_glTexImage2D(GLenum a0, GLint a1, GLint a2, GLsizei a3, GLsizei a4, GLint a5, GLenum a6, GLenum a7, const void * a8) { if (!g_gl_functions[942]) { report_missing_gl_function(942); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *))g_gl_functions[942])(a0, a1, a2, a3, a4, a5, a6, a7, a8); }
static MAC void call_glTexImage2DMultisample(GLenum a0, GLsizei a1, GLenum a2, GLsizei a3, GLsizei a4, GLboolean a5) { if (!g_gl_functions[943]) { report_missing_gl_function(943); return; } ((void (WINAPI *)(GLenum, GLsizei, GLenum, GLsizei, GLsizei, GLboolean))g_gl_functions[943])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glTexImage3D(GLenum a0, GLint a1, GLint a2, GLsizei a3, GLsizei a4, GLsizei a5, GLint a6, GLenum a7, GLenum a8, const void * a9) { if (!g_gl_functions[944]) { report_missing_gl_function(944); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLsizei, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *))g_gl_functions[944])(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9); }
static MAC void call_glTexImage3DMultisample(GLenum a0, GLsizei a1, GLenum a2, GLsizei a3, GLsizei a4, GLsizei a5, GLboolean a6) { if (!g_gl_functions[945]) { report_missing_gl_function(945); return; } ((void (WINAPI *)(GLenum, GLsizei, GLenum, GLsizei, GLsizei, GLsizei, GLboolean))g_gl_functions[945])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glTexParameterIiv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[946]) { report_missing_gl_function(946); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[946])(a0, a1, a2); }
static MAC void call_glTexParameterIivEXT(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[947]) { report_missing_gl_function(947); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[947])(a0, a1, a2); }
static MAC void call_glTexParameterIuiv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[948]) { report_missing_gl_function(948); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[948])(a0, a1, a2); }
static MAC void call_glTexParameterIuivEXT(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[949]) { report_missing_gl_function(949); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[949])(a0, a1, a2); }
static MAC void call_glTexParameterf(GLenum a0, GLenum a1, GLfloat a2) { if (!g_gl_functions[950]) { report_missing_gl_function(950); return; } ((void (WINAPI *)(GLenum, GLenum, GLfloat))g_gl_functions[950])(a0, a1, a2); }
static MAC void call_glTexParameterfv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[951]) { report_missing_gl_function(951); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[951])(a0, a1, a2); }
static MAC void call_glTexParameteri(GLenum a0, GLenum a1, GLint a2) { if (!g_gl_functions[952]) { report_missing_gl_function(952); return; } ((void (WINAPI *)(GLenum, GLenum, GLint))g_gl_functions[952])(a0, a1, a2); }
static MAC void call_glTexParameteriv(GLenum a0, GLenum a1, const void * a2) { if (!g_gl_functions[953]) { report_missing_gl_function(953); return; } ((void (WINAPI *)(GLenum, GLenum, const void *))g_gl_functions[953])(a0, a1, a2); }
static MAC void call_glTexStorage1D(GLenum a0, GLsizei a1, GLenum a2, GLsizei a3) { if (!g_gl_functions[954]) { report_missing_gl_function(954); return; } ((void (WINAPI *)(GLenum, GLsizei, GLenum, GLsizei))g_gl_functions[954])(a0, a1, a2, a3); }
static MAC void call_glTexStorage2D(GLenum a0, GLsizei a1, GLenum a2, GLsizei a3, GLsizei a4) { if (!g_gl_functions[955]) { report_missing_gl_function(955); return; } ((void (WINAPI *)(GLenum, GLsizei, GLenum, GLsizei, GLsizei))g_gl_functions[955])(a0, a1, a2, a3, a4); }
static MAC void call_glTexStorage3D(GLenum a0, GLsizei a1, GLenum a2, GLsizei a3, GLsizei a4, GLsizei a5) { if (!g_gl_functions[956]) { report_missing_gl_function(956); return; } ((void (WINAPI *)(GLenum, GLsizei, GLenum, GLsizei, GLsizei, GLsizei))g_gl_functions[956])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glTexSubImage1D(GLenum a0, GLint a1, GLint a2, GLsizei a3, GLenum a4, GLenum a5, const void * a6) { if (!g_gl_functions[957]) { report_missing_gl_function(957); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLsizei, GLenum, GLenum, const void *))g_gl_functions[957])(a0, a1, a2, a3, a4, a5, a6); }
static MAC void call_glTexSubImage2D(GLenum a0, GLint a1, GLint a2, GLint a3, GLsizei a4, GLsizei a5, GLenum a6, GLenum a7, const void * a8) { if (!g_gl_functions[958]) { report_missing_gl_function(958); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void *))g_gl_functions[958])(a0, a1, a2, a3, a4, a5, a6, a7, a8); }
static MAC void call_glTexSubImage3D(GLenum a0, GLint a1, GLint a2, GLint a3, GLint a4, GLsizei a5, GLsizei a6, GLsizei a7, GLenum a8, GLenum a9, const void * a10) { if (!g_gl_functions[959]) { report_missing_gl_function(959); return; } ((void (WINAPI *)(GLenum, GLint, GLint, GLint, GLint, GLsizei, GLsizei, GLsizei, GLenum, GLenum, const void *))g_gl_functions[959])(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10); }
static MAC void call_glTextureBarrierNV(void) { if (!g_gl_functions[960]) { report_missing_gl_function(960); return; } ((void (WINAPI *)(void))g_gl_functions[960])(); }
static MAC void call_glTextureRangeAPPLE(GLenum a0, GLsizei a1, const void * a2) { if (!g_gl_functions[961]) { report_missing_gl_function(961); return; } ((void (WINAPI *)(GLenum, GLsizei, const void *))g_gl_functions[961])(a0, a1, a2); }
static MAC void call_glTransformFeedbackVaryings(GLuint a0, GLsizei a1, const void * a2, GLenum a3) { if (!g_gl_functions[962]) { report_missing_gl_function(962); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *, GLenum))g_gl_functions[962])(a0, a1, a2, a3); }
static MAC void call_glTransformFeedbackVaryingsEXT(GLuint a0, GLsizei a1, const void * a2, GLenum a3) { if (!g_gl_functions[963]) { report_missing_gl_function(963); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *, GLenum))g_gl_functions[963])(a0, a1, a2, a3); }
static MAC void call_glTranslated(GLdouble a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[964]) { report_missing_gl_function(964); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble))g_gl_functions[964])(a0, a1, a2); }
static MAC void call_glTranslatef(GLfloat a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[965]) { report_missing_gl_function(965); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat))g_gl_functions[965])(a0, a1, a2); }
static MAC void call_glUniform1d(GLint a0, GLdouble a1) { if (!g_gl_functions[966]) { report_missing_gl_function(966); return; } ((void (WINAPI *)(GLint, GLdouble))g_gl_functions[966])(a0, a1); }
static MAC void call_glUniform1dv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[967]) { report_missing_gl_function(967); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[967])(a0, a1, a2); }
static MAC void call_glUniform1f(GLint a0, GLfloat a1) { if (!g_gl_functions[968]) { report_missing_gl_function(968); return; } ((void (WINAPI *)(GLint, GLfloat))g_gl_functions[968])(a0, a1); }
static MAC void call_glUniform1fARB(GLint a0, GLfloat a1) { if (!g_gl_functions[969]) { report_missing_gl_function(969); return; } ((void (WINAPI *)(GLint, GLfloat))g_gl_functions[969])(a0, a1); }
static MAC void call_glUniform1fv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[970]) { report_missing_gl_function(970); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[970])(a0, a1, a2); }
static MAC void call_glUniform1fvARB(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[971]) { report_missing_gl_function(971); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[971])(a0, a1, a2); }
static MAC void call_glUniform1i(GLint a0, GLint a1) { if (!g_gl_functions[972]) { report_missing_gl_function(972); return; } ((void (WINAPI *)(GLint, GLint))g_gl_functions[972])(a0, a1); }
static MAC void call_glUniform1iARB(GLint a0, GLint a1) { if (!g_gl_functions[973]) { report_missing_gl_function(973); return; } ((void (WINAPI *)(GLint, GLint))g_gl_functions[973])(a0, a1); }
static MAC void call_glUniform1iv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[974]) { report_missing_gl_function(974); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[974])(a0, a1, a2); }
static MAC void call_glUniform1ivARB(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[975]) { report_missing_gl_function(975); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[975])(a0, a1, a2); }
static MAC void call_glUniform1ui(GLint a0, GLuint a1) { if (!g_gl_functions[976]) { report_missing_gl_function(976); return; } ((void (WINAPI *)(GLint, GLuint))g_gl_functions[976])(a0, a1); }
static MAC void call_glUniform1uiEXT(GLint a0, GLuint a1) { if (!g_gl_functions[977]) { report_missing_gl_function(977); return; } ((void (WINAPI *)(GLint, GLuint))g_gl_functions[977])(a0, a1); }
static MAC void call_glUniform1uiv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[978]) { report_missing_gl_function(978); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[978])(a0, a1, a2); }
static MAC void call_glUniform1uivEXT(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[979]) { report_missing_gl_function(979); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[979])(a0, a1, a2); }
static MAC void call_glUniform2d(GLint a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[980]) { report_missing_gl_function(980); return; } ((void (WINAPI *)(GLint, GLdouble, GLdouble))g_gl_functions[980])(a0, a1, a2); }
static MAC void call_glUniform2dv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[981]) { report_missing_gl_function(981); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[981])(a0, a1, a2); }
static MAC void call_glUniform2f(GLint a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[982]) { report_missing_gl_function(982); return; } ((void (WINAPI *)(GLint, GLfloat, GLfloat))g_gl_functions[982])(a0, a1, a2); }
static MAC void call_glUniform2fARB(GLint a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[983]) { report_missing_gl_function(983); return; } ((void (WINAPI *)(GLint, GLfloat, GLfloat))g_gl_functions[983])(a0, a1, a2); }
static MAC void call_glUniform2fv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[984]) { report_missing_gl_function(984); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[984])(a0, a1, a2); }
static MAC void call_glUniform2fvARB(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[985]) { report_missing_gl_function(985); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[985])(a0, a1, a2); }
static MAC void call_glUniform2i(GLint a0, GLint a1, GLint a2) { if (!g_gl_functions[986]) { report_missing_gl_function(986); return; } ((void (WINAPI *)(GLint, GLint, GLint))g_gl_functions[986])(a0, a1, a2); }
static MAC void call_glUniform2iARB(GLint a0, GLint a1, GLint a2) { if (!g_gl_functions[987]) { report_missing_gl_function(987); return; } ((void (WINAPI *)(GLint, GLint, GLint))g_gl_functions[987])(a0, a1, a2); }
static MAC void call_glUniform2iv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[988]) { report_missing_gl_function(988); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[988])(a0, a1, a2); }
static MAC void call_glUniform2ivARB(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[989]) { report_missing_gl_function(989); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[989])(a0, a1, a2); }
static MAC void call_glUniform2ui(GLint a0, GLuint a1, GLuint a2) { if (!g_gl_functions[990]) { report_missing_gl_function(990); return; } ((void (WINAPI *)(GLint, GLuint, GLuint))g_gl_functions[990])(a0, a1, a2); }
static MAC void call_glUniform2uiEXT(GLint a0, GLuint a1, GLuint a2) { if (!g_gl_functions[991]) { report_missing_gl_function(991); return; } ((void (WINAPI *)(GLint, GLuint, GLuint))g_gl_functions[991])(a0, a1, a2); }
static MAC void call_glUniform2uiv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[992]) { report_missing_gl_function(992); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[992])(a0, a1, a2); }
static MAC void call_glUniform2uivEXT(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[993]) { report_missing_gl_function(993); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[993])(a0, a1, a2); }
static MAC void call_glUniform3d(GLint a0, GLdouble a1, GLdouble a2, GLdouble a3) { if (!g_gl_functions[994]) { report_missing_gl_function(994); return; } ((void (WINAPI *)(GLint, GLdouble, GLdouble, GLdouble))g_gl_functions[994])(a0, a1, a2, a3); }
static MAC void call_glUniform3dv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[995]) { report_missing_gl_function(995); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[995])(a0, a1, a2); }
static MAC void call_glUniform3f(GLint a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[996]) { report_missing_gl_function(996); return; } ((void (WINAPI *)(GLint, GLfloat, GLfloat, GLfloat))g_gl_functions[996])(a0, a1, a2, a3); }
static MAC void call_glUniform3fARB(GLint a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[997]) { report_missing_gl_function(997); return; } ((void (WINAPI *)(GLint, GLfloat, GLfloat, GLfloat))g_gl_functions[997])(a0, a1, a2, a3); }
static MAC void call_glUniform3fv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[998]) { report_missing_gl_function(998); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[998])(a0, a1, a2); }
static MAC void call_glUniform3fvARB(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[999]) { report_missing_gl_function(999); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[999])(a0, a1, a2); }
static MAC void call_glUniform3i(GLint a0, GLint a1, GLint a2, GLint a3) { if (!g_gl_functions[1000]) { report_missing_gl_function(1000); return; } ((void (WINAPI *)(GLint, GLint, GLint, GLint))g_gl_functions[1000])(a0, a1, a2, a3); }
static MAC void call_glUniform3iARB(GLint a0, GLint a1, GLint a2, GLint a3) { if (!g_gl_functions[1001]) { report_missing_gl_function(1001); return; } ((void (WINAPI *)(GLint, GLint, GLint, GLint))g_gl_functions[1001])(a0, a1, a2, a3); }
static MAC void call_glUniform3iv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[1002]) { report_missing_gl_function(1002); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[1002])(a0, a1, a2); }
static MAC void call_glUniform3ivARB(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[1003]) { report_missing_gl_function(1003); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[1003])(a0, a1, a2); }
static MAC void call_glUniform3ui(GLint a0, GLuint a1, GLuint a2, GLuint a3) { if (!g_gl_functions[1004]) { report_missing_gl_function(1004); return; } ((void (WINAPI *)(GLint, GLuint, GLuint, GLuint))g_gl_functions[1004])(a0, a1, a2, a3); }
static MAC void call_glUniform3uiEXT(GLint a0, GLuint a1, GLuint a2, GLuint a3) { if (!g_gl_functions[1005]) { report_missing_gl_function(1005); return; } ((void (WINAPI *)(GLint, GLuint, GLuint, GLuint))g_gl_functions[1005])(a0, a1, a2, a3); }
static MAC void call_glUniform3uiv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[1006]) { report_missing_gl_function(1006); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[1006])(a0, a1, a2); }
static MAC void call_glUniform3uivEXT(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[1007]) { report_missing_gl_function(1007); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[1007])(a0, a1, a2); }
static MAC void call_glUniform4d(GLint a0, GLdouble a1, GLdouble a2, GLdouble a3, GLdouble a4) { if (!g_gl_functions[1008]) { report_missing_gl_function(1008); return; } ((void (WINAPI *)(GLint, GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[1008])(a0, a1, a2, a3, a4); }
static MAC void call_glUniform4dv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[1009]) { report_missing_gl_function(1009); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[1009])(a0, a1, a2); }
static MAC void call_glUniform4f(GLint a0, GLfloat a1, GLfloat a2, GLfloat a3, GLfloat a4) { if (!g_gl_functions[1010]) { report_missing_gl_function(1010); return; } ((void (WINAPI *)(GLint, GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[1010])(a0, a1, a2, a3, a4); }
static MAC void call_glUniform4fARB(GLint a0, GLfloat a1, GLfloat a2, GLfloat a3, GLfloat a4) { if (!g_gl_functions[1011]) { report_missing_gl_function(1011); return; } ((void (WINAPI *)(GLint, GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[1011])(a0, a1, a2, a3, a4); }
static MAC void call_glUniform4fv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[1012]) { report_missing_gl_function(1012); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[1012])(a0, a1, a2); }
static MAC void call_glUniform4fvARB(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[1013]) { report_missing_gl_function(1013); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[1013])(a0, a1, a2); }
static MAC void call_glUniform4i(GLint a0, GLint a1, GLint a2, GLint a3, GLint a4) { if (!g_gl_functions[1014]) { report_missing_gl_function(1014); return; } ((void (WINAPI *)(GLint, GLint, GLint, GLint, GLint))g_gl_functions[1014])(a0, a1, a2, a3, a4); }
static MAC void call_glUniform4iARB(GLint a0, GLint a1, GLint a2, GLint a3, GLint a4) { if (!g_gl_functions[1015]) { report_missing_gl_function(1015); return; } ((void (WINAPI *)(GLint, GLint, GLint, GLint, GLint))g_gl_functions[1015])(a0, a1, a2, a3, a4); }
static MAC void call_glUniform4iv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[1016]) { report_missing_gl_function(1016); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[1016])(a0, a1, a2); }
static MAC void call_glUniform4ivARB(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[1017]) { report_missing_gl_function(1017); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[1017])(a0, a1, a2); }
static MAC void call_glUniform4ui(GLint a0, GLuint a1, GLuint a2, GLuint a3, GLuint a4) { if (!g_gl_functions[1018]) { report_missing_gl_function(1018); return; } ((void (WINAPI *)(GLint, GLuint, GLuint, GLuint, GLuint))g_gl_functions[1018])(a0, a1, a2, a3, a4); }
static MAC void call_glUniform4uiEXT(GLint a0, GLuint a1, GLuint a2, GLuint a3, GLuint a4) { if (!g_gl_functions[1019]) { report_missing_gl_function(1019); return; } ((void (WINAPI *)(GLint, GLuint, GLuint, GLuint, GLuint))g_gl_functions[1019])(a0, a1, a2, a3, a4); }
static MAC void call_glUniform4uiv(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[1020]) { report_missing_gl_function(1020); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[1020])(a0, a1, a2); }
static MAC void call_glUniform4uivEXT(GLint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[1021]) { report_missing_gl_function(1021); return; } ((void (WINAPI *)(GLint, GLsizei, const void *))g_gl_functions[1021])(a0, a1, a2); }
static MAC void call_glUniformBlockBinding(GLuint a0, GLuint a1, GLuint a2) { if (!g_gl_functions[1022]) { report_missing_gl_function(1022); return; } ((void (WINAPI *)(GLuint, GLuint, GLuint))g_gl_functions[1022])(a0, a1, a2); }
static MAC void call_glUniformBufferEXT(GLuint a0, GLint a1, GLuint a2) { if (!g_gl_functions[1023]) { report_missing_gl_function(1023); return; } ((void (WINAPI *)(GLuint, GLint, GLuint))g_gl_functions[1023])(a0, a1, a2); }
static MAC void call_glUniformMatrix2dv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1024]) { report_missing_gl_function(1024); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1024])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix2fv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1025]) { report_missing_gl_function(1025); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1025])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix2fvARB(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1026]) { report_missing_gl_function(1026); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1026])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix2x3dv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1027]) { report_missing_gl_function(1027); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1027])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix2x3fv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1028]) { report_missing_gl_function(1028); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1028])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix2x4dv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1029]) { report_missing_gl_function(1029); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1029])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix2x4fv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1030]) { report_missing_gl_function(1030); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1030])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix3dv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1031]) { report_missing_gl_function(1031); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1031])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix3fv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1032]) { report_missing_gl_function(1032); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1032])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix3fvARB(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1033]) { report_missing_gl_function(1033); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1033])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix3x2dv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1034]) { report_missing_gl_function(1034); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1034])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix3x2fv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1035]) { report_missing_gl_function(1035); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1035])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix3x4dv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1036]) { report_missing_gl_function(1036); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1036])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix3x4fv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1037]) { report_missing_gl_function(1037); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1037])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix4dv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1038]) { report_missing_gl_function(1038); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1038])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix4fv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1039]) { report_missing_gl_function(1039); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1039])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix4fvARB(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1040]) { report_missing_gl_function(1040); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1040])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix4x2dv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1041]) { report_missing_gl_function(1041); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1041])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix4x2fv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1042]) { report_missing_gl_function(1042); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1042])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix4x3dv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1043]) { report_missing_gl_function(1043); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1043])(a0, a1, a2, a3); }
static MAC void call_glUniformMatrix4x3fv(GLint a0, GLsizei a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1044]) { report_missing_gl_function(1044); return; } ((void (WINAPI *)(GLint, GLsizei, GLboolean, const void *))g_gl_functions[1044])(a0, a1, a2, a3); }
static MAC void call_glUniformSubroutinesuiv(GLenum a0, GLsizei a1, const void * a2) { if (!g_gl_functions[1045]) { report_missing_gl_function(1045); return; } ((void (WINAPI *)(GLenum, GLsizei, const void *))g_gl_functions[1045])(a0, a1, a2); }
static MAC void call_glUnlockArraysEXT(void) { if (!g_gl_functions[1046]) { report_missing_gl_function(1046); return; } ((void (WINAPI *)(void))g_gl_functions[1046])(); }
static MAC GLboolean call_glUnmapBuffer(GLenum a0) { if (!g_gl_functions[1047]) { report_missing_gl_function(1047); return 0; } return ((GLboolean (WINAPI *)(GLenum))g_gl_functions[1047])(a0); }
static MAC GLboolean call_glUnmapBufferARB(GLenum a0) { if (!g_gl_functions[1048]) { report_missing_gl_function(1048); return 0; } return ((GLboolean (WINAPI *)(GLenum))g_gl_functions[1048])(a0); }
static MAC void call_glUseProgram(GLuint a0) { if (!g_gl_functions[1049]) { report_missing_gl_function(1049); return; } ((void (WINAPI *)(GLuint))g_gl_functions[1049])(a0); }
static MAC void call_glUseProgramObjectARB(GLhandleARB a0) { if (!g_gl_functions[1050]) { report_missing_gl_function(1050); return; } ((void (WINAPI *)(GLhandleARB))g_gl_functions[1050])(a0); }
static MAC void call_glUseProgramStages(GLuint a0, GLbitfield a1, GLuint a2) { if (!g_gl_functions[1051]) { report_missing_gl_function(1051); return; } ((void (WINAPI *)(GLuint, GLbitfield, GLuint))g_gl_functions[1051])(a0, a1, a2); }
static MAC void call_glValidateProgram(GLuint a0) { if (!g_gl_functions[1052]) { report_missing_gl_function(1052); return; } ((void (WINAPI *)(GLuint))g_gl_functions[1052])(a0); }
static MAC void call_glValidateProgramARB(GLhandleARB a0) { if (!g_gl_functions[1053]) { report_missing_gl_function(1053); return; } ((void (WINAPI *)(GLhandleARB))g_gl_functions[1053])(a0); }
static MAC void call_glValidateProgramPipeline(GLuint a0) { if (!g_gl_functions[1054]) { report_missing_gl_function(1054); return; } ((void (WINAPI *)(GLuint))g_gl_functions[1054])(a0); }
static MAC void call_glVertex2d(GLdouble a0, GLdouble a1) { if (!g_gl_functions[1055]) { report_missing_gl_function(1055); return; } ((void (WINAPI *)(GLdouble, GLdouble))g_gl_functions[1055])(a0, a1); }
static MAC void call_glVertex2dv(const void * a0) { if (!g_gl_functions[1056]) { report_missing_gl_function(1056); return; } ((void (WINAPI *)(const void *))g_gl_functions[1056])(a0); }
static MAC void call_glVertex2f(GLfloat a0, GLfloat a1) { if (!g_gl_functions[1057]) { report_missing_gl_function(1057); return; } ((void (WINAPI *)(GLfloat, GLfloat))g_gl_functions[1057])(a0, a1); }
static MAC void call_glVertex2fv(const void * a0) { if (!g_gl_functions[1058]) { report_missing_gl_function(1058); return; } ((void (WINAPI *)(const void *))g_gl_functions[1058])(a0); }
static MAC void call_glVertex2i(GLint a0, GLint a1) { if (!g_gl_functions[1059]) { report_missing_gl_function(1059); return; } ((void (WINAPI *)(GLint, GLint))g_gl_functions[1059])(a0, a1); }
static MAC void call_glVertex2iv(const void * a0) { if (!g_gl_functions[1060]) { report_missing_gl_function(1060); return; } ((void (WINAPI *)(const void *))g_gl_functions[1060])(a0); }
static MAC void call_glVertex2s(GLshort a0, GLshort a1) { if (!g_gl_functions[1061]) { report_missing_gl_function(1061); return; } ((void (WINAPI *)(GLshort, GLshort))g_gl_functions[1061])(a0, a1); }
static MAC void call_glVertex2sv(const void * a0) { if (!g_gl_functions[1062]) { report_missing_gl_function(1062); return; } ((void (WINAPI *)(const void *))g_gl_functions[1062])(a0); }
static MAC void call_glVertex3d(GLdouble a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[1063]) { report_missing_gl_function(1063); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble))g_gl_functions[1063])(a0, a1, a2); }
static MAC void call_glVertex3dv(const void * a0) { if (!g_gl_functions[1064]) { report_missing_gl_function(1064); return; } ((void (WINAPI *)(const void *))g_gl_functions[1064])(a0); }
static MAC void call_glVertex3f(GLfloat a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[1065]) { report_missing_gl_function(1065); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat))g_gl_functions[1065])(a0, a1, a2); }
static MAC void call_glVertex3fv(const void * a0) { if (!g_gl_functions[1066]) { report_missing_gl_function(1066); return; } ((void (WINAPI *)(const void *))g_gl_functions[1066])(a0); }
static MAC void call_glVertex3i(GLint a0, GLint a1, GLint a2) { if (!g_gl_functions[1067]) { report_missing_gl_function(1067); return; } ((void (WINAPI *)(GLint, GLint, GLint))g_gl_functions[1067])(a0, a1, a2); }
static MAC void call_glVertex3iv(const void * a0) { if (!g_gl_functions[1068]) { report_missing_gl_function(1068); return; } ((void (WINAPI *)(const void *))g_gl_functions[1068])(a0); }
static MAC void call_glVertex3s(GLshort a0, GLshort a1, GLshort a2) { if (!g_gl_functions[1069]) { report_missing_gl_function(1069); return; } ((void (WINAPI *)(GLshort, GLshort, GLshort))g_gl_functions[1069])(a0, a1, a2); }
static MAC void call_glVertex3sv(const void * a0) { if (!g_gl_functions[1070]) { report_missing_gl_function(1070); return; } ((void (WINAPI *)(const void *))g_gl_functions[1070])(a0); }
static MAC void call_glVertex4d(GLdouble a0, GLdouble a1, GLdouble a2, GLdouble a3) { if (!g_gl_functions[1071]) { report_missing_gl_function(1071); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[1071])(a0, a1, a2, a3); }
static MAC void call_glVertex4dv(const void * a0) { if (!g_gl_functions[1072]) { report_missing_gl_function(1072); return; } ((void (WINAPI *)(const void *))g_gl_functions[1072])(a0); }
static MAC void call_glVertex4f(GLfloat a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[1073]) { report_missing_gl_function(1073); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[1073])(a0, a1, a2, a3); }
static MAC void call_glVertex4fv(const void * a0) { if (!g_gl_functions[1074]) { report_missing_gl_function(1074); return; } ((void (WINAPI *)(const void *))g_gl_functions[1074])(a0); }
static MAC void call_glVertex4i(GLint a0, GLint a1, GLint a2, GLint a3) { if (!g_gl_functions[1075]) { report_missing_gl_function(1075); return; } ((void (WINAPI *)(GLint, GLint, GLint, GLint))g_gl_functions[1075])(a0, a1, a2, a3); }
static MAC void call_glVertex4iv(const void * a0) { if (!g_gl_functions[1076]) { report_missing_gl_function(1076); return; } ((void (WINAPI *)(const void *))g_gl_functions[1076])(a0); }
static MAC void call_glVertex4s(GLshort a0, GLshort a1, GLshort a2, GLshort a3) { if (!g_gl_functions[1077]) { report_missing_gl_function(1077); return; } ((void (WINAPI *)(GLshort, GLshort, GLshort, GLshort))g_gl_functions[1077])(a0, a1, a2, a3); }
static MAC void call_glVertex4sv(const void * a0) { if (!g_gl_functions[1078]) { report_missing_gl_function(1078); return; } ((void (WINAPI *)(const void *))g_gl_functions[1078])(a0); }
static MAC void call_glVertexArrayParameteriAPPLE(GLenum a0, GLint a1) { if (!g_gl_functions[1079]) { report_missing_gl_function(1079); return; } ((void (WINAPI *)(GLenum, GLint))g_gl_functions[1079])(a0, a1); }
static MAC void call_glVertexArrayRangeAPPLE(GLsizei a0, const void * a1) { if (!g_gl_functions[1080]) { report_missing_gl_function(1080); return; } ((void (WINAPI *)(GLsizei, const void *))g_gl_functions[1080])(a0, a1); }
static MAC void call_glVertexAttrib1d(GLuint a0, GLdouble a1) { if (!g_gl_functions[1081]) { report_missing_gl_function(1081); return; } ((void (WINAPI *)(GLuint, GLdouble))g_gl_functions[1081])(a0, a1); }
static MAC void call_glVertexAttrib1dARB(GLuint a0, GLdouble a1) { if (!g_gl_functions[1082]) { report_missing_gl_function(1082); return; } ((void (WINAPI *)(GLuint, GLdouble))g_gl_functions[1082])(a0, a1); }
static MAC void call_glVertexAttrib1dv(GLuint a0, const void * a1) { if (!g_gl_functions[1083]) { report_missing_gl_function(1083); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1083])(a0, a1); }
static MAC void call_glVertexAttrib1dvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1084]) { report_missing_gl_function(1084); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1084])(a0, a1); }
static MAC void call_glVertexAttrib1f(GLuint a0, GLfloat a1) { if (!g_gl_functions[1085]) { report_missing_gl_function(1085); return; } ((void (WINAPI *)(GLuint, GLfloat))g_gl_functions[1085])(a0, a1); }
static MAC void call_glVertexAttrib1fARB(GLuint a0, GLfloat a1) { if (!g_gl_functions[1086]) { report_missing_gl_function(1086); return; } ((void (WINAPI *)(GLuint, GLfloat))g_gl_functions[1086])(a0, a1); }
static MAC void call_glVertexAttrib1fv(GLuint a0, const void * a1) { if (!g_gl_functions[1087]) { report_missing_gl_function(1087); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1087])(a0, a1); }
static MAC void call_glVertexAttrib1fvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1088]) { report_missing_gl_function(1088); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1088])(a0, a1); }
static MAC void call_glVertexAttrib1s(GLuint a0, GLshort a1) { if (!g_gl_functions[1089]) { report_missing_gl_function(1089); return; } ((void (WINAPI *)(GLuint, GLshort))g_gl_functions[1089])(a0, a1); }
static MAC void call_glVertexAttrib1sARB(GLuint a0, GLshort a1) { if (!g_gl_functions[1090]) { report_missing_gl_function(1090); return; } ((void (WINAPI *)(GLuint, GLshort))g_gl_functions[1090])(a0, a1); }
static MAC void call_glVertexAttrib1sv(GLuint a0, const void * a1) { if (!g_gl_functions[1091]) { report_missing_gl_function(1091); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1091])(a0, a1); }
static MAC void call_glVertexAttrib1svARB(GLuint a0, const void * a1) { if (!g_gl_functions[1092]) { report_missing_gl_function(1092); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1092])(a0, a1); }
static MAC void call_glVertexAttrib2d(GLuint a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[1093]) { report_missing_gl_function(1093); return; } ((void (WINAPI *)(GLuint, GLdouble, GLdouble))g_gl_functions[1093])(a0, a1, a2); }
static MAC void call_glVertexAttrib2dARB(GLuint a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[1094]) { report_missing_gl_function(1094); return; } ((void (WINAPI *)(GLuint, GLdouble, GLdouble))g_gl_functions[1094])(a0, a1, a2); }
static MAC void call_glVertexAttrib2dv(GLuint a0, const void * a1) { if (!g_gl_functions[1095]) { report_missing_gl_function(1095); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1095])(a0, a1); }
static MAC void call_glVertexAttrib2dvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1096]) { report_missing_gl_function(1096); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1096])(a0, a1); }
static MAC void call_glVertexAttrib2f(GLuint a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[1097]) { report_missing_gl_function(1097); return; } ((void (WINAPI *)(GLuint, GLfloat, GLfloat))g_gl_functions[1097])(a0, a1, a2); }
static MAC void call_glVertexAttrib2fARB(GLuint a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[1098]) { report_missing_gl_function(1098); return; } ((void (WINAPI *)(GLuint, GLfloat, GLfloat))g_gl_functions[1098])(a0, a1, a2); }
static MAC void call_glVertexAttrib2fv(GLuint a0, const void * a1) { if (!g_gl_functions[1099]) { report_missing_gl_function(1099); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1099])(a0, a1); }
static MAC void call_glVertexAttrib2fvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1100]) { report_missing_gl_function(1100); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1100])(a0, a1); }
static MAC void call_glVertexAttrib2s(GLuint a0, GLshort a1, GLshort a2) { if (!g_gl_functions[1101]) { report_missing_gl_function(1101); return; } ((void (WINAPI *)(GLuint, GLshort, GLshort))g_gl_functions[1101])(a0, a1, a2); }
static MAC void call_glVertexAttrib2sARB(GLuint a0, GLshort a1, GLshort a2) { if (!g_gl_functions[1102]) { report_missing_gl_function(1102); return; } ((void (WINAPI *)(GLuint, GLshort, GLshort))g_gl_functions[1102])(a0, a1, a2); }
static MAC void call_glVertexAttrib2sv(GLuint a0, const void * a1) { if (!g_gl_functions[1103]) { report_missing_gl_function(1103); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1103])(a0, a1); }
static MAC void call_glVertexAttrib2svARB(GLuint a0, const void * a1) { if (!g_gl_functions[1104]) { report_missing_gl_function(1104); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1104])(a0, a1); }
static MAC void call_glVertexAttrib3d(GLuint a0, GLdouble a1, GLdouble a2, GLdouble a3) { if (!g_gl_functions[1105]) { report_missing_gl_function(1105); return; } ((void (WINAPI *)(GLuint, GLdouble, GLdouble, GLdouble))g_gl_functions[1105])(a0, a1, a2, a3); }
static MAC void call_glVertexAttrib3dARB(GLuint a0, GLdouble a1, GLdouble a2, GLdouble a3) { if (!g_gl_functions[1106]) { report_missing_gl_function(1106); return; } ((void (WINAPI *)(GLuint, GLdouble, GLdouble, GLdouble))g_gl_functions[1106])(a0, a1, a2, a3); }
static MAC void call_glVertexAttrib3dv(GLuint a0, const void * a1) { if (!g_gl_functions[1107]) { report_missing_gl_function(1107); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1107])(a0, a1); }
static MAC void call_glVertexAttrib3dvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1108]) { report_missing_gl_function(1108); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1108])(a0, a1); }
static MAC void call_glVertexAttrib3f(GLuint a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[1109]) { report_missing_gl_function(1109); return; } ((void (WINAPI *)(GLuint, GLfloat, GLfloat, GLfloat))g_gl_functions[1109])(a0, a1, a2, a3); }
static MAC void call_glVertexAttrib3fARB(GLuint a0, GLfloat a1, GLfloat a2, GLfloat a3) { if (!g_gl_functions[1110]) { report_missing_gl_function(1110); return; } ((void (WINAPI *)(GLuint, GLfloat, GLfloat, GLfloat))g_gl_functions[1110])(a0, a1, a2, a3); }
static MAC void call_glVertexAttrib3fv(GLuint a0, const void * a1) { if (!g_gl_functions[1111]) { report_missing_gl_function(1111); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1111])(a0, a1); }
static MAC void call_glVertexAttrib3fvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1112]) { report_missing_gl_function(1112); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1112])(a0, a1); }
static MAC void call_glVertexAttrib3s(GLuint a0, GLshort a1, GLshort a2, GLshort a3) { if (!g_gl_functions[1113]) { report_missing_gl_function(1113); return; } ((void (WINAPI *)(GLuint, GLshort, GLshort, GLshort))g_gl_functions[1113])(a0, a1, a2, a3); }
static MAC void call_glVertexAttrib3sARB(GLuint a0, GLshort a1, GLshort a2, GLshort a3) { if (!g_gl_functions[1114]) { report_missing_gl_function(1114); return; } ((void (WINAPI *)(GLuint, GLshort, GLshort, GLshort))g_gl_functions[1114])(a0, a1, a2, a3); }
static MAC void call_glVertexAttrib3sv(GLuint a0, const void * a1) { if (!g_gl_functions[1115]) { report_missing_gl_function(1115); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1115])(a0, a1); }
static MAC void call_glVertexAttrib3svARB(GLuint a0, const void * a1) { if (!g_gl_functions[1116]) { report_missing_gl_function(1116); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1116])(a0, a1); }
static MAC void call_glVertexAttrib4Nbv(GLuint a0, const void * a1) { if (!g_gl_functions[1117]) { report_missing_gl_function(1117); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1117])(a0, a1); }
static MAC void call_glVertexAttrib4NbvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1118]) { report_missing_gl_function(1118); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1118])(a0, a1); }
static MAC void call_glVertexAttrib4Niv(GLuint a0, const void * a1) { if (!g_gl_functions[1119]) { report_missing_gl_function(1119); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1119])(a0, a1); }
static MAC void call_glVertexAttrib4NivARB(GLuint a0, const void * a1) { if (!g_gl_functions[1120]) { report_missing_gl_function(1120); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1120])(a0, a1); }
static MAC void call_glVertexAttrib4Nsv(GLuint a0, const void * a1) { if (!g_gl_functions[1121]) { report_missing_gl_function(1121); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1121])(a0, a1); }
static MAC void call_glVertexAttrib4NsvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1122]) { report_missing_gl_function(1122); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1122])(a0, a1); }
static MAC void call_glVertexAttrib4Nub(GLuint a0, GLubyte a1, GLubyte a2, GLubyte a3, GLubyte a4) { if (!g_gl_functions[1123]) { report_missing_gl_function(1123); return; } ((void (WINAPI *)(GLuint, GLubyte, GLubyte, GLubyte, GLubyte))g_gl_functions[1123])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttrib4NubARB(GLuint a0, GLubyte a1, GLubyte a2, GLubyte a3, GLubyte a4) { if (!g_gl_functions[1124]) { report_missing_gl_function(1124); return; } ((void (WINAPI *)(GLuint, GLubyte, GLubyte, GLubyte, GLubyte))g_gl_functions[1124])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttrib4Nubv(GLuint a0, const void * a1) { if (!g_gl_functions[1125]) { report_missing_gl_function(1125); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1125])(a0, a1); }
static MAC void call_glVertexAttrib4NubvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1126]) { report_missing_gl_function(1126); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1126])(a0, a1); }
static MAC void call_glVertexAttrib4Nuiv(GLuint a0, const void * a1) { if (!g_gl_functions[1127]) { report_missing_gl_function(1127); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1127])(a0, a1); }
static MAC void call_glVertexAttrib4NuivARB(GLuint a0, const void * a1) { if (!g_gl_functions[1128]) { report_missing_gl_function(1128); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1128])(a0, a1); }
static MAC void call_glVertexAttrib4Nusv(GLuint a0, const void * a1) { if (!g_gl_functions[1129]) { report_missing_gl_function(1129); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1129])(a0, a1); }
static MAC void call_glVertexAttrib4NusvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1130]) { report_missing_gl_function(1130); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1130])(a0, a1); }
static MAC void call_glVertexAttrib4bv(GLuint a0, const void * a1) { if (!g_gl_functions[1131]) { report_missing_gl_function(1131); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1131])(a0, a1); }
static MAC void call_glVertexAttrib4bvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1132]) { report_missing_gl_function(1132); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1132])(a0, a1); }
static MAC void call_glVertexAttrib4d(GLuint a0, GLdouble a1, GLdouble a2, GLdouble a3, GLdouble a4) { if (!g_gl_functions[1133]) { report_missing_gl_function(1133); return; } ((void (WINAPI *)(GLuint, GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[1133])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttrib4dARB(GLuint a0, GLdouble a1, GLdouble a2, GLdouble a3, GLdouble a4) { if (!g_gl_functions[1134]) { report_missing_gl_function(1134); return; } ((void (WINAPI *)(GLuint, GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[1134])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttrib4dv(GLuint a0, const void * a1) { if (!g_gl_functions[1135]) { report_missing_gl_function(1135); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1135])(a0, a1); }
static MAC void call_glVertexAttrib4dvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1136]) { report_missing_gl_function(1136); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1136])(a0, a1); }
static MAC void call_glVertexAttrib4f(GLuint a0, GLfloat a1, GLfloat a2, GLfloat a3, GLfloat a4) { if (!g_gl_functions[1137]) { report_missing_gl_function(1137); return; } ((void (WINAPI *)(GLuint, GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[1137])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttrib4fARB(GLuint a0, GLfloat a1, GLfloat a2, GLfloat a3, GLfloat a4) { if (!g_gl_functions[1138]) { report_missing_gl_function(1138); return; } ((void (WINAPI *)(GLuint, GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[1138])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttrib4fv(GLuint a0, const void * a1) { if (!g_gl_functions[1139]) { report_missing_gl_function(1139); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1139])(a0, a1); }
static MAC void call_glVertexAttrib4fvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1140]) { report_missing_gl_function(1140); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1140])(a0, a1); }
static MAC void call_glVertexAttrib4iv(GLuint a0, const void * a1) { if (!g_gl_functions[1141]) { report_missing_gl_function(1141); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1141])(a0, a1); }
static MAC void call_glVertexAttrib4ivARB(GLuint a0, const void * a1) { if (!g_gl_functions[1142]) { report_missing_gl_function(1142); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1142])(a0, a1); }
static MAC void call_glVertexAttrib4s(GLuint a0, GLshort a1, GLshort a2, GLshort a3, GLshort a4) { if (!g_gl_functions[1143]) { report_missing_gl_function(1143); return; } ((void (WINAPI *)(GLuint, GLshort, GLshort, GLshort, GLshort))g_gl_functions[1143])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttrib4sARB(GLuint a0, GLshort a1, GLshort a2, GLshort a3, GLshort a4) { if (!g_gl_functions[1144]) { report_missing_gl_function(1144); return; } ((void (WINAPI *)(GLuint, GLshort, GLshort, GLshort, GLshort))g_gl_functions[1144])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttrib4sv(GLuint a0, const void * a1) { if (!g_gl_functions[1145]) { report_missing_gl_function(1145); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1145])(a0, a1); }
static MAC void call_glVertexAttrib4svARB(GLuint a0, const void * a1) { if (!g_gl_functions[1146]) { report_missing_gl_function(1146); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1146])(a0, a1); }
static MAC void call_glVertexAttrib4ubv(GLuint a0, const void * a1) { if (!g_gl_functions[1147]) { report_missing_gl_function(1147); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1147])(a0, a1); }
static MAC void call_glVertexAttrib4ubvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1148]) { report_missing_gl_function(1148); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1148])(a0, a1); }
static MAC void call_glVertexAttrib4uiv(GLuint a0, const void * a1) { if (!g_gl_functions[1149]) { report_missing_gl_function(1149); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1149])(a0, a1); }
static MAC void call_glVertexAttrib4uivARB(GLuint a0, const void * a1) { if (!g_gl_functions[1150]) { report_missing_gl_function(1150); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1150])(a0, a1); }
static MAC void call_glVertexAttrib4usv(GLuint a0, const void * a1) { if (!g_gl_functions[1151]) { report_missing_gl_function(1151); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1151])(a0, a1); }
static MAC void call_glVertexAttrib4usvARB(GLuint a0, const void * a1) { if (!g_gl_functions[1152]) { report_missing_gl_function(1152); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1152])(a0, a1); }
static MAC void call_glVertexAttribDivisor(GLuint a0, GLuint a1) { if (!g_gl_functions[1153]) { report_missing_gl_function(1153); return; } ((void (WINAPI *)(GLuint, GLuint))g_gl_functions[1153])(a0, a1); }
static MAC void call_glVertexAttribDivisorARB(GLuint a0, GLuint a1) { if (!g_gl_functions[1154]) { report_missing_gl_function(1154); return; } ((void (WINAPI *)(GLuint, GLuint))g_gl_functions[1154])(a0, a1); }
static MAC void call_glVertexAttribI1i(GLuint a0, GLint a1) { if (!g_gl_functions[1155]) { report_missing_gl_function(1155); return; } ((void (WINAPI *)(GLuint, GLint))g_gl_functions[1155])(a0, a1); }
static MAC void call_glVertexAttribI1iEXT(GLuint a0, GLint a1) { if (!g_gl_functions[1156]) { report_missing_gl_function(1156); return; } ((void (WINAPI *)(GLuint, GLint))g_gl_functions[1156])(a0, a1); }
static MAC void call_glVertexAttribI1iv(GLuint a0, const void * a1) { if (!g_gl_functions[1157]) { report_missing_gl_function(1157); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1157])(a0, a1); }
static MAC void call_glVertexAttribI1ivEXT(GLuint a0, const void * a1) { if (!g_gl_functions[1158]) { report_missing_gl_function(1158); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1158])(a0, a1); }
static MAC void call_glVertexAttribI1ui(GLuint a0, GLuint a1) { if (!g_gl_functions[1159]) { report_missing_gl_function(1159); return; } ((void (WINAPI *)(GLuint, GLuint))g_gl_functions[1159])(a0, a1); }
static MAC void call_glVertexAttribI1uiEXT(GLuint a0, GLuint a1) { if (!g_gl_functions[1160]) { report_missing_gl_function(1160); return; } ((void (WINAPI *)(GLuint, GLuint))g_gl_functions[1160])(a0, a1); }
static MAC void call_glVertexAttribI1uiv(GLuint a0, const void * a1) { if (!g_gl_functions[1161]) { report_missing_gl_function(1161); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1161])(a0, a1); }
static MAC void call_glVertexAttribI1uivEXT(GLuint a0, const void * a1) { if (!g_gl_functions[1162]) { report_missing_gl_function(1162); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1162])(a0, a1); }
static MAC void call_glVertexAttribI2i(GLuint a0, GLint a1, GLint a2) { if (!g_gl_functions[1163]) { report_missing_gl_function(1163); return; } ((void (WINAPI *)(GLuint, GLint, GLint))g_gl_functions[1163])(a0, a1, a2); }
static MAC void call_glVertexAttribI2iEXT(GLuint a0, GLint a1, GLint a2) { if (!g_gl_functions[1164]) { report_missing_gl_function(1164); return; } ((void (WINAPI *)(GLuint, GLint, GLint))g_gl_functions[1164])(a0, a1, a2); }
static MAC void call_glVertexAttribI2iv(GLuint a0, const void * a1) { if (!g_gl_functions[1165]) { report_missing_gl_function(1165); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1165])(a0, a1); }
static MAC void call_glVertexAttribI2ivEXT(GLuint a0, const void * a1) { if (!g_gl_functions[1166]) { report_missing_gl_function(1166); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1166])(a0, a1); }
static MAC void call_glVertexAttribI2ui(GLuint a0, GLuint a1, GLuint a2) { if (!g_gl_functions[1167]) { report_missing_gl_function(1167); return; } ((void (WINAPI *)(GLuint, GLuint, GLuint))g_gl_functions[1167])(a0, a1, a2); }
static MAC void call_glVertexAttribI2uiEXT(GLuint a0, GLuint a1, GLuint a2) { if (!g_gl_functions[1168]) { report_missing_gl_function(1168); return; } ((void (WINAPI *)(GLuint, GLuint, GLuint))g_gl_functions[1168])(a0, a1, a2); }
static MAC void call_glVertexAttribI2uiv(GLuint a0, const void * a1) { if (!g_gl_functions[1169]) { report_missing_gl_function(1169); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1169])(a0, a1); }
static MAC void call_glVertexAttribI2uivEXT(GLuint a0, const void * a1) { if (!g_gl_functions[1170]) { report_missing_gl_function(1170); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1170])(a0, a1); }
static MAC void call_glVertexAttribI3i(GLuint a0, GLint a1, GLint a2, GLint a3) { if (!g_gl_functions[1171]) { report_missing_gl_function(1171); return; } ((void (WINAPI *)(GLuint, GLint, GLint, GLint))g_gl_functions[1171])(a0, a1, a2, a3); }
static MAC void call_glVertexAttribI3iEXT(GLuint a0, GLint a1, GLint a2, GLint a3) { if (!g_gl_functions[1172]) { report_missing_gl_function(1172); return; } ((void (WINAPI *)(GLuint, GLint, GLint, GLint))g_gl_functions[1172])(a0, a1, a2, a3); }
static MAC void call_glVertexAttribI3iv(GLuint a0, const void * a1) { if (!g_gl_functions[1173]) { report_missing_gl_function(1173); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1173])(a0, a1); }
static MAC void call_glVertexAttribI3ivEXT(GLuint a0, const void * a1) { if (!g_gl_functions[1174]) { report_missing_gl_function(1174); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1174])(a0, a1); }
static MAC void call_glVertexAttribI3ui(GLuint a0, GLuint a1, GLuint a2, GLuint a3) { if (!g_gl_functions[1175]) { report_missing_gl_function(1175); return; } ((void (WINAPI *)(GLuint, GLuint, GLuint, GLuint))g_gl_functions[1175])(a0, a1, a2, a3); }
static MAC void call_glVertexAttribI3uiEXT(GLuint a0, GLuint a1, GLuint a2, GLuint a3) { if (!g_gl_functions[1176]) { report_missing_gl_function(1176); return; } ((void (WINAPI *)(GLuint, GLuint, GLuint, GLuint))g_gl_functions[1176])(a0, a1, a2, a3); }
static MAC void call_glVertexAttribI3uiv(GLuint a0, const void * a1) { if (!g_gl_functions[1177]) { report_missing_gl_function(1177); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1177])(a0, a1); }
static MAC void call_glVertexAttribI3uivEXT(GLuint a0, const void * a1) { if (!g_gl_functions[1178]) { report_missing_gl_function(1178); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1178])(a0, a1); }
static MAC void call_glVertexAttribI4bv(GLuint a0, const void * a1) { if (!g_gl_functions[1179]) { report_missing_gl_function(1179); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1179])(a0, a1); }
static MAC void call_glVertexAttribI4bvEXT(GLuint a0, const void * a1) { if (!g_gl_functions[1180]) { report_missing_gl_function(1180); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1180])(a0, a1); }
static MAC void call_glVertexAttribI4i(GLuint a0, GLint a1, GLint a2, GLint a3, GLint a4) { if (!g_gl_functions[1181]) { report_missing_gl_function(1181); return; } ((void (WINAPI *)(GLuint, GLint, GLint, GLint, GLint))g_gl_functions[1181])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttribI4iEXT(GLuint a0, GLint a1, GLint a2, GLint a3, GLint a4) { if (!g_gl_functions[1182]) { report_missing_gl_function(1182); return; } ((void (WINAPI *)(GLuint, GLint, GLint, GLint, GLint))g_gl_functions[1182])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttribI4iv(GLuint a0, const void * a1) { if (!g_gl_functions[1183]) { report_missing_gl_function(1183); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1183])(a0, a1); }
static MAC void call_glVertexAttribI4ivEXT(GLuint a0, const void * a1) { if (!g_gl_functions[1184]) { report_missing_gl_function(1184); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1184])(a0, a1); }
static MAC void call_glVertexAttribI4sv(GLuint a0, const void * a1) { if (!g_gl_functions[1185]) { report_missing_gl_function(1185); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1185])(a0, a1); }
static MAC void call_glVertexAttribI4svEXT(GLuint a0, const void * a1) { if (!g_gl_functions[1186]) { report_missing_gl_function(1186); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1186])(a0, a1); }
static MAC void call_glVertexAttribI4ubv(GLuint a0, const void * a1) { if (!g_gl_functions[1187]) { report_missing_gl_function(1187); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1187])(a0, a1); }
static MAC void call_glVertexAttribI4ubvEXT(GLuint a0, const void * a1) { if (!g_gl_functions[1188]) { report_missing_gl_function(1188); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1188])(a0, a1); }
static MAC void call_glVertexAttribI4ui(GLuint a0, GLuint a1, GLuint a2, GLuint a3, GLuint a4) { if (!g_gl_functions[1189]) { report_missing_gl_function(1189); return; } ((void (WINAPI *)(GLuint, GLuint, GLuint, GLuint, GLuint))g_gl_functions[1189])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttribI4uiEXT(GLuint a0, GLuint a1, GLuint a2, GLuint a3, GLuint a4) { if (!g_gl_functions[1190]) { report_missing_gl_function(1190); return; } ((void (WINAPI *)(GLuint, GLuint, GLuint, GLuint, GLuint))g_gl_functions[1190])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttribI4uiv(GLuint a0, const void * a1) { if (!g_gl_functions[1191]) { report_missing_gl_function(1191); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1191])(a0, a1); }
static MAC void call_glVertexAttribI4uivEXT(GLuint a0, const void * a1) { if (!g_gl_functions[1192]) { report_missing_gl_function(1192); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1192])(a0, a1); }
static MAC void call_glVertexAttribI4usv(GLuint a0, const void * a1) { if (!g_gl_functions[1193]) { report_missing_gl_function(1193); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1193])(a0, a1); }
static MAC void call_glVertexAttribI4usvEXT(GLuint a0, const void * a1) { if (!g_gl_functions[1194]) { report_missing_gl_function(1194); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1194])(a0, a1); }
static MAC void call_glVertexAttribIPointer(GLuint a0, GLint a1, GLenum a2, GLsizei a3, const void * a4) { if (!g_gl_functions[1195]) { report_missing_gl_function(1195); return; } ((void (WINAPI *)(GLuint, GLint, GLenum, GLsizei, const void *))g_gl_functions[1195])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttribIPointerEXT(GLuint a0, GLint a1, GLenum a2, GLsizei a3, const void * a4) { if (!g_gl_functions[1196]) { report_missing_gl_function(1196); return; } ((void (WINAPI *)(GLuint, GLint, GLenum, GLsizei, const void *))g_gl_functions[1196])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttribL1d(GLuint a0, GLdouble a1) { if (!g_gl_functions[1197]) { report_missing_gl_function(1197); return; } ((void (WINAPI *)(GLuint, GLdouble))g_gl_functions[1197])(a0, a1); }
static MAC void call_glVertexAttribL1dv(GLuint a0, const void * a1) { if (!g_gl_functions[1198]) { report_missing_gl_function(1198); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1198])(a0, a1); }
static MAC void call_glVertexAttribL2d(GLuint a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[1199]) { report_missing_gl_function(1199); return; } ((void (WINAPI *)(GLuint, GLdouble, GLdouble))g_gl_functions[1199])(a0, a1, a2); }
static MAC void call_glVertexAttribL2dv(GLuint a0, const void * a1) { if (!g_gl_functions[1200]) { report_missing_gl_function(1200); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1200])(a0, a1); }
static MAC void call_glVertexAttribL3d(GLuint a0, GLdouble a1, GLdouble a2, GLdouble a3) { if (!g_gl_functions[1201]) { report_missing_gl_function(1201); return; } ((void (WINAPI *)(GLuint, GLdouble, GLdouble, GLdouble))g_gl_functions[1201])(a0, a1, a2, a3); }
static MAC void call_glVertexAttribL3dv(GLuint a0, const void * a1) { if (!g_gl_functions[1202]) { report_missing_gl_function(1202); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1202])(a0, a1); }
static MAC void call_glVertexAttribL4d(GLuint a0, GLdouble a1, GLdouble a2, GLdouble a3, GLdouble a4) { if (!g_gl_functions[1203]) { report_missing_gl_function(1203); return; } ((void (WINAPI *)(GLuint, GLdouble, GLdouble, GLdouble, GLdouble))g_gl_functions[1203])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttribL4dv(GLuint a0, const void * a1) { if (!g_gl_functions[1204]) { report_missing_gl_function(1204); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1204])(a0, a1); }
static MAC void call_glVertexAttribLPointer(GLuint a0, GLint a1, GLenum a2, GLsizei a3, const void * a4) { if (!g_gl_functions[1205]) { report_missing_gl_function(1205); return; } ((void (WINAPI *)(GLuint, GLint, GLenum, GLsizei, const void *))g_gl_functions[1205])(a0, a1, a2, a3, a4); }
static MAC void call_glVertexAttribP1ui(GLuint a0, GLenum a1, GLboolean a2, GLuint a3) { if (!g_gl_functions[1206]) { report_missing_gl_function(1206); return; } ((void (WINAPI *)(GLuint, GLenum, GLboolean, GLuint))g_gl_functions[1206])(a0, a1, a2, a3); }
static MAC void call_glVertexAttribP1uiv(GLuint a0, GLenum a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1207]) { report_missing_gl_function(1207); return; } ((void (WINAPI *)(GLuint, GLenum, GLboolean, const void *))g_gl_functions[1207])(a0, a1, a2, a3); }
static MAC void call_glVertexAttribP2ui(GLuint a0, GLenum a1, GLboolean a2, GLuint a3) { if (!g_gl_functions[1208]) { report_missing_gl_function(1208); return; } ((void (WINAPI *)(GLuint, GLenum, GLboolean, GLuint))g_gl_functions[1208])(a0, a1, a2, a3); }
static MAC void call_glVertexAttribP2uiv(GLuint a0, GLenum a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1209]) { report_missing_gl_function(1209); return; } ((void (WINAPI *)(GLuint, GLenum, GLboolean, const void *))g_gl_functions[1209])(a0, a1, a2, a3); }
static MAC void call_glVertexAttribP3ui(GLuint a0, GLenum a1, GLboolean a2, GLuint a3) { if (!g_gl_functions[1210]) { report_missing_gl_function(1210); return; } ((void (WINAPI *)(GLuint, GLenum, GLboolean, GLuint))g_gl_functions[1210])(a0, a1, a2, a3); }
static MAC void call_glVertexAttribP3uiv(GLuint a0, GLenum a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1211]) { report_missing_gl_function(1211); return; } ((void (WINAPI *)(GLuint, GLenum, GLboolean, const void *))g_gl_functions[1211])(a0, a1, a2, a3); }
static MAC void call_glVertexAttribP4ui(GLuint a0, GLenum a1, GLboolean a2, GLuint a3) { if (!g_gl_functions[1212]) { report_missing_gl_function(1212); return; } ((void (WINAPI *)(GLuint, GLenum, GLboolean, GLuint))g_gl_functions[1212])(a0, a1, a2, a3); }
static MAC void call_glVertexAttribP4uiv(GLuint a0, GLenum a1, GLboolean a2, const void * a3) { if (!g_gl_functions[1213]) { report_missing_gl_function(1213); return; } ((void (WINAPI *)(GLuint, GLenum, GLboolean, const void *))g_gl_functions[1213])(a0, a1, a2, a3); }
static MAC void call_glVertexAttribPointer(GLuint a0, GLint a1, GLenum a2, GLboolean a3, GLsizei a4, const void * a5) { if (!g_gl_functions[1214]) { report_missing_gl_function(1214); return; } ((void (WINAPI *)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void *))g_gl_functions[1214])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glVertexAttribPointerARB(GLuint a0, GLint a1, GLenum a2, GLboolean a3, GLsizei a4, const void * a5) { if (!g_gl_functions[1215]) { report_missing_gl_function(1215); return; } ((void (WINAPI *)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void *))g_gl_functions[1215])(a0, a1, a2, a3, a4, a5); }
static MAC void call_glVertexBlendARB(GLint a0) { if (!g_gl_functions[1216]) { report_missing_gl_function(1216); return; } ((void (WINAPI *)(GLint))g_gl_functions[1216])(a0); }
static MAC void call_glVertexPointer(GLint a0, GLenum a1, GLsizei a2, const void * a3) { if (!g_gl_functions[1217]) { report_missing_gl_function(1217); return; } ((void (WINAPI *)(GLint, GLenum, GLsizei, const void *))g_gl_functions[1217])(a0, a1, a2, a3); }
static MAC void call_glViewport(GLint a0, GLint a1, GLsizei a2, GLsizei a3) { if (!g_gl_functions[1218]) { report_missing_gl_function(1218); return; } ((void (WINAPI *)(GLint, GLint, GLsizei, GLsizei))g_gl_functions[1218])(a0, a1, a2, a3); }
static MAC void call_glViewportArrayv(GLuint a0, GLsizei a1, const void * a2) { if (!g_gl_functions[1219]) { report_missing_gl_function(1219); return; } ((void (WINAPI *)(GLuint, GLsizei, const void *))g_gl_functions[1219])(a0, a1, a2); }
static MAC void call_glViewportIndexedf(GLuint a0, GLfloat a1, GLfloat a2, GLfloat a3, GLfloat a4) { if (!g_gl_functions[1220]) { report_missing_gl_function(1220); return; } ((void (WINAPI *)(GLuint, GLfloat, GLfloat, GLfloat, GLfloat))g_gl_functions[1220])(a0, a1, a2, a3, a4); }
static MAC void call_glViewportIndexedfv(GLuint a0, const void * a1) { if (!g_gl_functions[1221]) { report_missing_gl_function(1221); return; } ((void (WINAPI *)(GLuint, const void *))g_gl_functions[1221])(a0, a1); }
static MAC void call_glWaitSync(GLsync a0, GLbitfield a1, GLuint64 a2) { if (!g_gl_functions[1222]) { report_missing_gl_function(1222); return; } ((void (WINAPI *)(GLsync, GLbitfield, GLuint64))g_gl_functions[1222])(a0, a1, a2); }
static MAC void call_glWeightPointerARB(GLint a0, GLenum a1, GLsizei a2, const void * a3) { if (!g_gl_functions[1223]) { report_missing_gl_function(1223); return; } ((void (WINAPI *)(GLint, GLenum, GLsizei, const void *))g_gl_functions[1223])(a0, a1, a2, a3); }
static MAC void call_glWeightbvARB(GLint a0, const void * a1) { if (!g_gl_functions[1224]) { report_missing_gl_function(1224); return; } ((void (WINAPI *)(GLint, const void *))g_gl_functions[1224])(a0, a1); }
static MAC void call_glWeightdvARB(GLint a0, const void * a1) { if (!g_gl_functions[1225]) { report_missing_gl_function(1225); return; } ((void (WINAPI *)(GLint, const void *))g_gl_functions[1225])(a0, a1); }
static MAC void call_glWeightfvARB(GLint a0, const void * a1) { if (!g_gl_functions[1226]) { report_missing_gl_function(1226); return; } ((void (WINAPI *)(GLint, const void *))g_gl_functions[1226])(a0, a1); }
static MAC void call_glWeightivARB(GLint a0, const void * a1) { if (!g_gl_functions[1227]) { report_missing_gl_function(1227); return; } ((void (WINAPI *)(GLint, const void *))g_gl_functions[1227])(a0, a1); }
static MAC void call_glWeightsvARB(GLint a0, const void * a1) { if (!g_gl_functions[1228]) { report_missing_gl_function(1228); return; } ((void (WINAPI *)(GLint, const void *))g_gl_functions[1228])(a0, a1); }
static MAC void call_glWeightubvARB(GLint a0, const void * a1) { if (!g_gl_functions[1229]) { report_missing_gl_function(1229); return; } ((void (WINAPI *)(GLint, const void *))g_gl_functions[1229])(a0, a1); }
static MAC void call_glWeightuivARB(GLint a0, const void * a1) { if (!g_gl_functions[1230]) { report_missing_gl_function(1230); return; } ((void (WINAPI *)(GLint, const void *))g_gl_functions[1230])(a0, a1); }
static MAC void call_glWeightusvARB(GLint a0, const void * a1) { if (!g_gl_functions[1231]) { report_missing_gl_function(1231); return; } ((void (WINAPI *)(GLint, const void *))g_gl_functions[1231])(a0, a1); }
static MAC void call_glWindowPos2d(GLdouble a0, GLdouble a1) { if (!g_gl_functions[1232]) { report_missing_gl_function(1232); return; } ((void (WINAPI *)(GLdouble, GLdouble))g_gl_functions[1232])(a0, a1); }
static MAC void call_glWindowPos2dARB(GLdouble a0, GLdouble a1) { if (!g_gl_functions[1233]) { report_missing_gl_function(1233); return; } ((void (WINAPI *)(GLdouble, GLdouble))g_gl_functions[1233])(a0, a1); }
static MAC void call_glWindowPos2dv(const void * a0) { if (!g_gl_functions[1234]) { report_missing_gl_function(1234); return; } ((void (WINAPI *)(const void *))g_gl_functions[1234])(a0); }
static MAC void call_glWindowPos2dvARB(const void * a0) { if (!g_gl_functions[1235]) { report_missing_gl_function(1235); return; } ((void (WINAPI *)(const void *))g_gl_functions[1235])(a0); }
static MAC void call_glWindowPos2f(GLfloat a0, GLfloat a1) { if (!g_gl_functions[1236]) { report_missing_gl_function(1236); return; } ((void (WINAPI *)(GLfloat, GLfloat))g_gl_functions[1236])(a0, a1); }
static MAC void call_glWindowPos2fARB(GLfloat a0, GLfloat a1) { if (!g_gl_functions[1237]) { report_missing_gl_function(1237); return; } ((void (WINAPI *)(GLfloat, GLfloat))g_gl_functions[1237])(a0, a1); }
static MAC void call_glWindowPos2fv(const void * a0) { if (!g_gl_functions[1238]) { report_missing_gl_function(1238); return; } ((void (WINAPI *)(const void *))g_gl_functions[1238])(a0); }
static MAC void call_glWindowPos2fvARB(const void * a0) { if (!g_gl_functions[1239]) { report_missing_gl_function(1239); return; } ((void (WINAPI *)(const void *))g_gl_functions[1239])(a0); }
static MAC void call_glWindowPos2i(GLint a0, GLint a1) { if (!g_gl_functions[1240]) { report_missing_gl_function(1240); return; } ((void (WINAPI *)(GLint, GLint))g_gl_functions[1240])(a0, a1); }
static MAC void call_glWindowPos2iARB(GLint a0, GLint a1) { if (!g_gl_functions[1241]) { report_missing_gl_function(1241); return; } ((void (WINAPI *)(GLint, GLint))g_gl_functions[1241])(a0, a1); }
static MAC void call_glWindowPos2iv(const void * a0) { if (!g_gl_functions[1242]) { report_missing_gl_function(1242); return; } ((void (WINAPI *)(const void *))g_gl_functions[1242])(a0); }
static MAC void call_glWindowPos2ivARB(const void * a0) { if (!g_gl_functions[1243]) { report_missing_gl_function(1243); return; } ((void (WINAPI *)(const void *))g_gl_functions[1243])(a0); }
static MAC void call_glWindowPos2s(GLshort a0, GLshort a1) { if (!g_gl_functions[1244]) { report_missing_gl_function(1244); return; } ((void (WINAPI *)(GLshort, GLshort))g_gl_functions[1244])(a0, a1); }
static MAC void call_glWindowPos2sARB(GLshort a0, GLshort a1) { if (!g_gl_functions[1245]) { report_missing_gl_function(1245); return; } ((void (WINAPI *)(GLshort, GLshort))g_gl_functions[1245])(a0, a1); }
static MAC void call_glWindowPos2sv(const void * a0) { if (!g_gl_functions[1246]) { report_missing_gl_function(1246); return; } ((void (WINAPI *)(const void *))g_gl_functions[1246])(a0); }
static MAC void call_glWindowPos2svARB(const void * a0) { if (!g_gl_functions[1247]) { report_missing_gl_function(1247); return; } ((void (WINAPI *)(const void *))g_gl_functions[1247])(a0); }
static MAC void call_glWindowPos3d(GLdouble a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[1248]) { report_missing_gl_function(1248); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble))g_gl_functions[1248])(a0, a1, a2); }
static MAC void call_glWindowPos3dARB(GLdouble a0, GLdouble a1, GLdouble a2) { if (!g_gl_functions[1249]) { report_missing_gl_function(1249); return; } ((void (WINAPI *)(GLdouble, GLdouble, GLdouble))g_gl_functions[1249])(a0, a1, a2); }
static MAC void call_glWindowPos3dv(const void * a0) { if (!g_gl_functions[1250]) { report_missing_gl_function(1250); return; } ((void (WINAPI *)(const void *))g_gl_functions[1250])(a0); }
static MAC void call_glWindowPos3dvARB(const void * a0) { if (!g_gl_functions[1251]) { report_missing_gl_function(1251); return; } ((void (WINAPI *)(const void *))g_gl_functions[1251])(a0); }
static MAC void call_glWindowPos3f(GLfloat a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[1252]) { report_missing_gl_function(1252); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat))g_gl_functions[1252])(a0, a1, a2); }
static MAC void call_glWindowPos3fARB(GLfloat a0, GLfloat a1, GLfloat a2) { if (!g_gl_functions[1253]) { report_missing_gl_function(1253); return; } ((void (WINAPI *)(GLfloat, GLfloat, GLfloat))g_gl_functions[1253])(a0, a1, a2); }
static MAC void call_glWindowPos3fv(const void * a0) { if (!g_gl_functions[1254]) { report_missing_gl_function(1254); return; } ((void (WINAPI *)(const void *))g_gl_functions[1254])(a0); }
static MAC void call_glWindowPos3fvARB(const void * a0) { if (!g_gl_functions[1255]) { report_missing_gl_function(1255); return; } ((void (WINAPI *)(const void *))g_gl_functions[1255])(a0); }
static MAC void call_glWindowPos3i(GLint a0, GLint a1, GLint a2) { if (!g_gl_functions[1256]) { report_missing_gl_function(1256); return; } ((void (WINAPI *)(GLint, GLint, GLint))g_gl_functions[1256])(a0, a1, a2); }
static MAC void call_glWindowPos3iARB(GLint a0, GLint a1, GLint a2) { if (!g_gl_functions[1257]) { report_missing_gl_function(1257); return; } ((void (WINAPI *)(GLint, GLint, GLint))g_gl_functions[1257])(a0, a1, a2); }
static MAC void call_glWindowPos3iv(const void * a0) { if (!g_gl_functions[1258]) { report_missing_gl_function(1258); return; } ((void (WINAPI *)(const void *))g_gl_functions[1258])(a0); }
static MAC void call_glWindowPos3ivARB(const void * a0) { if (!g_gl_functions[1259]) { report_missing_gl_function(1259); return; } ((void (WINAPI *)(const void *))g_gl_functions[1259])(a0); }
static MAC void call_glWindowPos3s(GLshort a0, GLshort a1, GLshort a2) { if (!g_gl_functions[1260]) { report_missing_gl_function(1260); return; } ((void (WINAPI *)(GLshort, GLshort, GLshort))g_gl_functions[1260])(a0, a1, a2); }
static MAC void call_glWindowPos3sARB(GLshort a0, GLshort a1, GLshort a2) { if (!g_gl_functions[1261]) { report_missing_gl_function(1261); return; } ((void (WINAPI *)(GLshort, GLshort, GLshort))g_gl_functions[1261])(a0, a1, a2); }
static MAC void call_glWindowPos3sv(const void * a0) { if (!g_gl_functions[1262]) { report_missing_gl_function(1262); return; } ((void (WINAPI *)(const void *))g_gl_functions[1262])(a0); }
static MAC void call_glWindowPos3svARB(const void * a0) { if (!g_gl_functions[1263]) { report_missing_gl_function(1263); return; } ((void (WINAPI *)(const void *))g_gl_functions[1263])(a0); }
static void *const g_gl_wrappers[GL_FUNCTION_COUNT] = {
call_glAccum,
call_glActiveShaderProgram,
call_glActiveStencilFaceEXT,
call_glActiveTexture,
call_glActiveTextureARB,
call_glAlphaFunc,
call_glAreTexturesResident,
call_glArrayElement,
call_glAttachObjectARB,
call_glAttachShader,
call_glBegin,
call_glBeginConditionalRender,
call_glBeginConditionalRenderNV,
call_glBeginQuery,
call_glBeginQueryARB,
call_glBeginQueryIndexed,
call_glBeginTransformFeedback,
call_glBeginTransformFeedbackEXT,
call_glBindAttribLocation,
call_glBindAttribLocationARB,
call_glBindBuffer,
call_glBindBufferARB,
call_glBindBufferBase,
call_glBindBufferBaseEXT,
call_glBindBufferOffsetEXT,
call_glBindBufferRange,
call_glBindBufferRangeEXT,
call_glBindFragDataLocation,
call_glBindFragDataLocationEXT,
call_glBindFragDataLocationIndexed,
call_glBindFramebuffer,
call_glBindFramebufferEXT,
call_glBindProgramARB,
call_glBindProgramPipeline,
call_glBindRenderbuffer,
call_glBindRenderbufferEXT,
call_glBindSampler,
call_glBindTexture,
call_glBindTransformFeedback,
call_glBindVertexArray,
call_glBindVertexArrayAPPLE,
call_glBitmap,
call_glBlendColor,
call_glBlendColorEXT,
call_glBlendEquation,
call_glBlendEquationEXT,
call_glBlendEquationSeparate,
call_glBlendEquationSeparateATI,
call_glBlendEquationSeparateEXT,
call_glBlendEquationSeparatei,
call_glBlendEquationSeparateiARB,
call_glBlendEquationi,
call_glBlendEquationiARB,
call_glBlendFunc,
call_glBlendFuncSeparate,
call_glBlendFuncSeparateEXT,
call_glBlendFuncSeparatei,
call_glBlendFuncSeparateiARB,
call_glBlendFunci,
call_glBlendFunciARB,
call_glBlitFramebuffer,
call_glBlitFramebufferEXT,
call_glBufferData,
call_glBufferDataARB,
call_glBufferParameteriAPPLE,
call_glBufferSubData,
call_glBufferSubDataARB,
call_glCallList,
call_glCallLists,
call_glCheckFramebufferStatus,
call_glCheckFramebufferStatusEXT,
call_glClampColor,
call_glClampColorARB,
call_glClear,
call_glClearAccum,
call_glClearBufferfi,
call_glClearBufferfv,
call_glClearBufferiv,
call_glClearBufferuiv,
call_glClearColor,
call_glClearColorIiEXT,
call_glClearColorIuiEXT,
call_glClearDepth,
call_glClearDepthf,
call_glClearIndex,
call_glClearStencil,
call_glClientActiveTexture,
call_glClientActiveTextureARB,
call_glClientWaitSync,
call_glClipPlane,
call_glColor3b,
call_glColor3bv,
call_glColor3d,
call_glColor3dv,
call_glColor3f,
call_glColor3fv,
call_glColor3i,
call_glColor3iv,
call_glColor3s,
call_glColor3sv,
call_glColor3ub,
call_glColor3ubv,
call_glColor3ui,
call_glColor3uiv,
call_glColor3us,
call_glColor3usv,
call_glColor4b,
call_glColor4bv,
call_glColor4d,
call_glColor4dv,
call_glColor4f,
call_glColor4fv,
call_glColor4i,
call_glColor4iv,
call_glColor4s,
call_glColor4sv,
call_glColor4ub,
call_glColor4ubv,
call_glColor4ui,
call_glColor4uiv,
call_glColor4us,
call_glColor4usv,
call_glColorMask,
call_glColorMaskIndexedEXT,
call_glColorMaski,
call_glColorMaterial,
call_glColorPointer,
call_glColorSubTable,
call_glColorSubTableEXT,
call_glColorTable,
call_glColorTableEXT,
call_glColorTableParameterfv,
call_glColorTableParameteriv,
call_glCombinerInputNV,
call_glCombinerOutputNV,
call_glCombinerParameterfNV,
call_glCombinerParameterfvNV,
call_glCombinerParameteriNV,
call_glCombinerParameterivNV,
call_glCombinerStageParameterfvNV,
call_glCompileShader,
call_glCompileShaderARB,
call_glCompileShaderIncludeARB,
call_glCompressedTexImage1D,
call_glCompressedTexImage1DARB,
call_glCompressedTexImage2D,
call_glCompressedTexImage2DARB,
call_glCompressedTexImage3D,
call_glCompressedTexImage3DARB,
call_glCompressedTexSubImage1D,
call_glCompressedTexSubImage1DARB,
call_glCompressedTexSubImage2D,
call_glCompressedTexSubImage2DARB,
call_glCompressedTexSubImage3D,
call_glCompressedTexSubImage3DARB,
call_glConvolutionFilter1D,
call_glConvolutionFilter2D,
call_glConvolutionParameterf,
call_glConvolutionParameterfv,
call_glConvolutionParameteri,
call_glConvolutionParameteriv,
call_glCopyBufferSubData,
call_glCopyColorSubTable,
call_glCopyColorTable,
call_glCopyConvolutionFilter1D,
call_glCopyConvolutionFilter2D,
call_glCopyPixels,
call_glCopyTexImage1D,
call_glCopyTexImage2D,
call_glCopyTexSubImage1D,
call_glCopyTexSubImage2D,
call_glCopyTexSubImage3D,
call_glCreateProgram,
call_glCreateProgramObjectARB,
call_glCreateShader,
call_glCreateShaderObjectARB,
call_glCreateShaderProgramv,
call_glCullFace,
call_glDeleteBuffers,
call_glDeleteBuffersARB,
call_glDeleteFencesAPPLE,
call_glDeleteFramebuffers,
call_glDeleteFramebuffersEXT,
call_glDeleteLists,
call_glDeleteNamedStringARB,
call_glDeleteObjectARB,
call_glDeleteProgram,
call_glDeleteProgramPipelines,
call_glDeleteProgramsARB,
call_glDeleteQueries,
call_glDeleteQueriesARB,
call_glDeleteRenderbuffers,
call_glDeleteRenderbuffersEXT,
call_glDeleteSamplers,
call_glDeleteShader,
call_glDeleteSync,
call_glDeleteTextures,
call_glDeleteTransformFeedbacks,
call_glDeleteVertexArrays,
call_glDeleteVertexArraysAPPLE,
call_glDepthBoundsEXT,
call_glDepthFunc,
call_glDepthMask,
call_glDepthRange,
call_glDepthRangeArrayv,
call_glDepthRangeIndexed,
call_glDepthRangef,
call_glDetachObjectARB,
call_glDetachShader,
call_glDisable,
call_glDisableClientState,
call_glDisableIndexedEXT,
call_glDisableVertexAttribAPPLE,
call_glDisableVertexAttribArray,
call_glDisableVertexAttribArrayARB,
call_glDisablei,
call_glDrawArrays,
call_glDrawArraysIndirect,
call_glDrawArraysInstanced,
call_glDrawArraysInstancedARB,
call_glDrawBuffer,
call_glDrawBuffers,
call_glDrawBuffersARB,
call_glDrawElementArrayAPPLE,
call_glDrawElements,
call_glDrawElementsBaseVertex,
call_glDrawElementsIndirect,
call_glDrawElementsInstanced,
call_glDrawElementsInstancedARB,
call_glDrawElementsInstancedBaseVertex,
call_glDrawPixels,
call_glDrawRangeElementArrayAPPLE,
call_glDrawRangeElements,
call_glDrawRangeElementsBaseVertex,
call_glDrawRangeElementsEXT,
call_glDrawTransformFeedback,
call_glDrawTransformFeedbackStream,
call_glEdgeFlag,
call_glEdgeFlagPointer,
call_glEdgeFlagv,
call_glElementPointerAPPLE,
call_glEnable,
call_glEnableClientState,
call_glEnableIndexedEXT,
call_glEnableVertexAttribAPPLE,
call_glEnableVertexAttribArray,
call_glEnableVertexAttribArrayARB,
call_glEnablei,
call_glEnd,
call_glEndConditionalRender,
call_glEndConditionalRenderNV,
call_glEndList,
call_glEndQuery,
call_glEndQueryARB,
call_glEndQueryIndexed,
call_glEndTransformFeedback,
call_glEndTransformFeedbackEXT,
call_glEvalCoord1d,
call_glEvalCoord1dv,
call_glEvalCoord1f,
call_glEvalCoord1fv,
call_glEvalCoord2d,
call_glEvalCoord2dv,
call_glEvalCoord2f,
call_glEvalCoord2fv,
call_glEvalMesh1,
call_glEvalMesh2,
call_glEvalPoint1,
call_glEvalPoint2,
call_glFeedbackBuffer,
call_glFenceSync,
call_glFinalCombinerInputNV,
call_glFinish,
call_glFinishFenceAPPLE,
call_glFinishObjectAPPLE,
call_glFlush,
call_glFlushMappedBufferRange,
call_glFlushMappedBufferRangeAPPLE,
call_glFlushVertexArrayRangeAPPLE,
call_glFogCoordPointer,
call_glFogCoordPointerEXT,
call_glFogCoordd,
call_glFogCoorddEXT,
call_glFogCoorddv,
call_glFogCoorddvEXT,
call_glFogCoordf,
call_glFogCoordfEXT,
call_glFogCoordfv,
call_glFogCoordfvEXT,
call_glFogf,
call_glFogfv,
call_glFogi,
call_glFogiv,
call_glFramebufferRenderbuffer,
call_glFramebufferRenderbufferEXT,
call_glFramebufferTexture,
call_glFramebufferTexture1D,
call_glFramebufferTexture1DEXT,
call_glFramebufferTexture2D,
call_glFramebufferTexture2DEXT,
call_glFramebufferTexture3D,
call_glFramebufferTexture3DEXT,
call_glFramebufferTextureEXT,
call_glFramebufferTextureFaceEXT,
call_glFramebufferTextureLayer,
call_glFramebufferTextureLayerEXT,
call_glFrontFace,
call_glFrustum,
call_glGenBuffers,
call_glGenBuffersARB,
call_glGenFencesAPPLE,
call_glGenFramebuffers,
call_glGenFramebuffersEXT,
call_glGenLists,
call_glGenProgramPipelines,
call_glGenProgramsARB,
call_glGenQueries,
call_glGenQueriesARB,
call_glGenRenderbuffers,
call_glGenRenderbuffersEXT,
call_glGenSamplers,
call_glGenTextures,
call_glGenTransformFeedbacks,
call_glGenVertexArrays,
call_glGenVertexArraysAPPLE,
call_glGenerateMipmap,
call_glGenerateMipmapEXT,
call_glGetActiveAttrib,
call_glGetActiveAttribARB,
call_glGetActiveSubroutineName,
call_glGetActiveSubroutineUniformName,
call_glGetActiveSubroutineUniformiv,
call_glGetActiveUniform,
call_glGetActiveUniformARB,
call_glGetActiveUniformBlockName,
call_glGetActiveUniformBlockiv,
call_glGetActiveUniformName,
call_glGetActiveUniformsiv,
call_glGetAttachedObjectsARB,
call_glGetAttachedShaders,
call_glGetAttribLocation,
call_glGetAttribLocationARB,
call_glGetBooleanIndexedvEXT,
call_glGetBooleani_v,
call_glGetBooleanv,
call_glGetBufferParameteri64v,
call_glGetBufferParameteriv,
call_glGetBufferParameterivARB,
call_glGetBufferPointerv,
call_glGetBufferPointervARB,
call_glGetBufferSubData,
call_glGetBufferSubDataARB,
call_glGetClipPlane,
call_glGetColorTable,
call_glGetColorTableEXT,
call_glGetColorTableParameterfv,
call_glGetColorTableParameterfvEXT,
call_glGetColorTableParameteriv,
call_glGetColorTableParameterivEXT,
call_glGetCombinerInputParameterfvNV,
call_glGetCombinerInputParameterivNV,
call_glGetCombinerOutputParameterfvNV,
call_glGetCombinerOutputParameterivNV,
call_glGetCombinerStageParameterfvNV,
call_glGetCompressedTexImage,
call_glGetCompressedTexImageARB,
call_glGetConvolutionFilter,
call_glGetConvolutionParameterfv,
call_glGetConvolutionParameteriv,
call_glGetDoublei_v,
call_glGetDoublev,
call_glGetError,
call_glGetFinalCombinerInputParameterfvNV,
call_glGetFinalCombinerInputParameterivNV,
call_glGetFloati_v,
call_glGetFloatv,
call_glGetFragDataIndex,
call_glGetFragDataLocation,
call_glGetFragDataLocationEXT,
call_glGetFramebufferAttachmentParameteriv,
call_glGetFramebufferAttachmentParameterivEXT,
call_glGetHandleARB,
call_glGetHistogram,
call_glGetHistogramParameterfv,
call_glGetHistogramParameteriv,
call_glGetInfoLogARB,
call_glGetInteger64i_v,
call_glGetInteger64v,
call_glGetIntegerIndexedvEXT,
call_glGetIntegeri_v,
call_glGetIntegerv,
call_glGetInternalformativ,
call_glGetLightfv,
call_glGetLightiv,
call_glGetMapdv,
call_glGetMapfv,
call_glGetMapiv,
call_glGetMaterialfv,
call_glGetMaterialiv,
call_glGetMinmax,
call_glGetMinmaxParameterfv,
call_glGetMinmaxParameteriv,
call_glGetMultisamplefv,
call_glGetNamedStringARB,
call_glGetNamedStringivARB,
call_glGetObjectLabelEXT,
call_glGetObjectParameterfvARB,
call_glGetObjectParameterivAPPLE,
call_glGetObjectParameterivARB,
call_glGetPixelMapfv,
call_glGetPixelMapuiv,
call_glGetPixelMapusv,
call_glGetPointerv,
call_glGetPolygonStipple,
call_glGetProgramBinary,
call_glGetProgramEnvParameterdvARB,
call_glGetProgramEnvParameterfvARB,
call_glGetProgramInfoLog,
call_glGetProgramLocalParameterdvARB,
call_glGetProgramLocalParameterfvARB,
call_glGetProgramPipelineInfoLog,
call_glGetProgramPipelineiv,
call_glGetProgramStageiv,
call_glGetProgramStringARB,
call_glGetProgramiv,
call_glGetProgramivARB,
call_glGetQueryIndexediv,
call_glGetQueryObjecti64v,
call_glGetQueryObjecti64vEXT,
call_glGetQueryObjectiv,
call_glGetQueryObjectivARB,
call_glGetQueryObjectui64v,
call_glGetQueryObjectui64vEXT,
call_glGetQueryObjectuiv,
call_glGetQueryObjectuivARB,
call_glGetQueryiv,
call_glGetQueryivARB,
call_glGetRenderbufferParameteriv,
call_glGetRenderbufferParameterivEXT,
call_glGetSamplerParameterIiv,
call_glGetSamplerParameterIuiv,
call_glGetSamplerParameterfv,
call_glGetSamplerParameteriv,
call_glGetSeparableFilter,
call_glGetShaderInfoLog,
call_glGetShaderPrecisionFormat,
call_glGetShaderSource,
call_glGetShaderSourceARB,
call_glGetShaderiv,
call_glGetString,
call_glGetStringi,
call_glGetSubroutineIndex,
call_glGetSubroutineUniformLocation,
call_glGetSynciv,
call_glGetTexEnvfv,
call_glGetTexEnviv,
call_glGetTexGendv,
call_glGetTexGenfv,
call_glGetTexGeniv,
call_glGetTexImage,
call_glGetTexLevelParameterfv,
call_glGetTexLevelParameteriv,
call_glGetTexParameterIiv,
call_glGetTexParameterIivEXT,
call_glGetTexParameterIuiv,
call_glGetTexParameterIuivEXT,
call_glGetTexParameterPointervAPPLE,
call_glGetTexParameterfv,
call_glGetTexParameteriv,
call_glGetTransformFeedbackVarying,
call_glGetTransformFeedbackVaryingEXT,
call_glGetUniformBlockIndex,
call_glGetUniformBufferSizeEXT,
call_glGetUniformIndices,
call_glGetUniformLocation,
call_glGetUniformLocationARB,
call_glGetUniformOffsetEXT,
call_glGetUniformSubroutineuiv,
call_glGetUniformdv,
call_glGetUniformfv,
call_glGetUniformfvARB,
call_glGetUniformiv,
call_glGetUniformivARB,
call_glGetUniformuiv,
call_glGetUniformuivEXT,
call_glGetVertexAttribIiv,
call_glGetVertexAttribIivEXT,
call_glGetVertexAttribIuiv,
call_glGetVertexAttribIuivEXT,
call_glGetVertexAttribLdv,
call_glGetVertexAttribPointerv,
call_glGetVertexAttribPointervARB,
call_glGetVertexAttribdv,
call_glGetVertexAttribdvARB,
call_glGetVertexAttribfv,
call_glGetVertexAttribfvARB,
call_glGetVertexAttribiv,
call_glGetVertexAttribivARB,
call_glHint,
call_glHistogram,
call_glIndexMask,
call_glIndexPointer,
call_glIndexd,
call_glIndexdv,
call_glIndexf,
call_glIndexfv,
call_glIndexi,
call_glIndexiv,
call_glIndexs,
call_glIndexsv,
call_glIndexub,
call_glIndexubv,
call_glInitNames,
call_glInsertEventMarkerEXT,
call_glInterleavedArrays,
call_glIsBuffer,
call_glIsBufferARB,
call_glIsEnabled,
call_glIsEnabledIndexedEXT,
call_glIsEnabledi,
call_glIsFenceAPPLE,
call_glIsFramebuffer,
call_glIsFramebufferEXT,
call_glIsList,
call_glIsNamedStringARB,
call_glIsProgram,
call_glIsProgramARB,
call_glIsProgramPipeline,
call_glIsQuery,
call_glIsQueryARB,
call_glIsRenderbuffer,
call_glIsRenderbufferEXT,
call_glIsSampler,
call_glIsShader,
call_glIsSync,
call_glIsTexture,
call_glIsTransformFeedback,
call_glIsVertexArray,
call_glIsVertexArrayAPPLE,
call_glIsVertexAttribEnabledAPPLE,
call_glLabelObjectEXT,
call_glLightModelf,
call_glLightModelfv,
call_glLightModeli,
call_glLightModeliv,
call_glLightf,
call_glLightfv,
call_glLighti,
call_glLightiv,
call_glLineStipple,
call_glLineWidth,
call_glLinkProgram,
call_glLinkProgramARB,
call_glListBase,
call_glLoadIdentity,
call_glLoadMatrixd,
call_glLoadMatrixf,
call_glLoadName,
call_glLoadTransposeMatrixd,
call_glLoadTransposeMatrixdARB,
call_glLoadTransposeMatrixf,
call_glLoadTransposeMatrixfARB,
call_glLockArraysEXT,
call_glLogicOp,
call_glMap1d,
call_glMap1f,
call_glMap2d,
call_glMap2f,
call_glMapBuffer,
call_glMapBufferARB,
call_glMapBufferRange,
call_glMapGrid1d,
call_glMapGrid1f,
call_glMapGrid2d,
call_glMapGrid2f,
call_glMapVertexAttrib1dAPPLE,
call_glMapVertexAttrib1fAPPLE,
call_glMapVertexAttrib2dAPPLE,
call_glMapVertexAttrib2fAPPLE,
call_glMaterialf,
call_glMaterialfv,
call_glMateriali,
call_glMaterialiv,
call_glMatrixMode,
call_glMinSampleShading,
call_glMinSampleShadingARB,
call_glMinmax,
call_glMultMatrixd,
call_glMultMatrixf,
call_glMultTransposeMatrixd,
call_glMultTransposeMatrixdARB,
call_glMultTransposeMatrixf,
call_glMultTransposeMatrixfARB,
call_glMultiDrawArrays,
call_glMultiDrawArraysEXT,
call_glMultiDrawElementArrayAPPLE,
call_glMultiDrawElements,
call_glMultiDrawElementsBaseVertex,
call_glMultiDrawElementsEXT,
call_glMultiDrawElementsIndirectAPPLE,
call_glMultiDrawRangeElementArrayAPPLE,
call_glMultiTexCoord1d,
call_glMultiTexCoord1dARB,
call_glMultiTexCoord1dv,
call_glMultiTexCoord1dvARB,
call_glMultiTexCoord1f,
call_glMultiTexCoord1fARB,
call_glMultiTexCoord1fv,
call_glMultiTexCoord1fvARB,
call_glMultiTexCoord1i,
call_glMultiTexCoord1iARB,
call_glMultiTexCoord1iv,
call_glMultiTexCoord1ivARB,
call_glMultiTexCoord1s,
call_glMultiTexCoord1sARB,
call_glMultiTexCoord1sv,
call_glMultiTexCoord1svARB,
call_glMultiTexCoord2d,
call_glMultiTexCoord2dARB,
call_glMultiTexCoord2dv,
call_glMultiTexCoord2dvARB,
call_glMultiTexCoord2f,
call_glMultiTexCoord2fARB,
call_glMultiTexCoord2fv,
call_glMultiTexCoord2fvARB,
call_glMultiTexCoord2i,
call_glMultiTexCoord2iARB,
call_glMultiTexCoord2iv,
call_glMultiTexCoord2ivARB,
call_glMultiTexCoord2s,
call_glMultiTexCoord2sARB,
call_glMultiTexCoord2sv,
call_glMultiTexCoord2svARB,
call_glMultiTexCoord3d,
call_glMultiTexCoord3dARB,
call_glMultiTexCoord3dv,
call_glMultiTexCoord3dvARB,
call_glMultiTexCoord3f,
call_glMultiTexCoord3fARB,
call_glMultiTexCoord3fv,
call_glMultiTexCoord3fvARB,
call_glMultiTexCoord3i,
call_glMultiTexCoord3iARB,
call_glMultiTexCoord3iv,
call_glMultiTexCoord3ivARB,
call_glMultiTexCoord3s,
call_glMultiTexCoord3sARB,
call_glMultiTexCoord3sv,
call_glMultiTexCoord3svARB,
call_glMultiTexCoord4d,
call_glMultiTexCoord4dARB,
call_glMultiTexCoord4dv,
call_glMultiTexCoord4dvARB,
call_glMultiTexCoord4f,
call_glMultiTexCoord4fARB,
call_glMultiTexCoord4fv,
call_glMultiTexCoord4fvARB,
call_glMultiTexCoord4i,
call_glMultiTexCoord4iARB,
call_glMultiTexCoord4iv,
call_glMultiTexCoord4ivARB,
call_glMultiTexCoord4s,
call_glMultiTexCoord4sARB,
call_glMultiTexCoord4sv,
call_glMultiTexCoord4svARB,
call_glNamedStringARB,
call_glNewList,
call_glNormal3b,
call_glNormal3bv,
call_glNormal3d,
call_glNormal3dv,
call_glNormal3f,
call_glNormal3fv,
call_glNormal3i,
call_glNormal3iv,
call_glNormal3s,
call_glNormal3sv,
call_glNormalPointer,
call_glObjectPurgeableAPPLE,
call_glObjectUnpurgeableAPPLE,
call_glOrtho,
call_glPNTrianglesfATI,
call_glPNTrianglesiATI,
call_glPassThrough,
call_glPatchParameterfv,
call_glPatchParameteri,
call_glPauseTransformFeedback,
call_glPixelMapfv,
call_glPixelMapuiv,
call_glPixelMapusv,
call_glPixelStoref,
call_glPixelStorei,
call_glPixelTransferf,
call_glPixelTransferi,
call_glPixelZoom,
call_glPointParameterf,
call_glPointParameterfARB,
call_glPointParameterfv,
call_glPointParameterfvARB,
call_glPointParameteri,
call_glPointParameteriNV,
call_glPointParameteriv,
call_glPointParameterivNV,
call_glPointSize,
call_glPolygonMode,
call_glPolygonOffset,
call_glPolygonStipple,
call_glPopAttrib,
call_glPopClientAttrib,
call_glPopGroupMarkerEXT,
call_glPopMatrix,
call_glPopName,
call_glPrimitiveRestartIndex,
call_glPrioritizeTextures,
call_glProgramBinary,
call_glProgramEnvParameter4dARB,
call_glProgramEnvParameter4dvARB,
call_glProgramEnvParameter4fARB,
call_glProgramEnvParameter4fvARB,
call_glProgramEnvParameters4fvEXT,
call_glProgramLocalParameter4dARB,
call_glProgramLocalParameter4dvARB,
call_glProgramLocalParameter4fARB,
call_glProgramLocalParameter4fvARB,
call_glProgramLocalParameters4fvEXT,
call_glProgramParameteri,
call_glProgramParameteriEXT,
call_glProgramStringARB,
call_glProgramUniform1d,
call_glProgramUniform1dv,
call_glProgramUniform1f,
call_glProgramUniform1fv,
call_glProgramUniform1i,
call_glProgramUniform1iv,
call_glProgramUniform1ui,
call_glProgramUniform1uiv,
call_glProgramUniform2d,
call_glProgramUniform2dv,
call_glProgramUniform2f,
call_glProgramUniform2fv,
call_glProgramUniform2i,
call_glProgramUniform2iv,
call_glProgramUniform2ui,
call_glProgramUniform2uiv,
call_glProgramUniform3d,
call_glProgramUniform3dv,
call_glProgramUniform3f,
call_glProgramUniform3fv,
call_glProgramUniform3i,
call_glProgramUniform3iv,
call_glProgramUniform3ui,
call_glProgramUniform3uiv,
call_glProgramUniform4d,
call_glProgramUniform4dv,
call_glProgramUniform4f,
call_glProgramUniform4fv,
call_glProgramUniform4i,
call_glProgramUniform4iv,
call_glProgramUniform4ui,
call_glProgramUniform4uiv,
call_glProgramUniformMatrix2dv,
call_glProgramUniformMatrix2fv,
call_glProgramUniformMatrix2x3dv,
call_glProgramUniformMatrix2x3fv,
call_glProgramUniformMatrix2x4dv,
call_glProgramUniformMatrix2x4fv,
call_glProgramUniformMatrix3dv,
call_glProgramUniformMatrix3fv,
call_glProgramUniformMatrix3x2dv,
call_glProgramUniformMatrix3x2fv,
call_glProgramUniformMatrix3x4dv,
call_glProgramUniformMatrix3x4fv,
call_glProgramUniformMatrix4dv,
call_glProgramUniformMatrix4fv,
call_glProgramUniformMatrix4x2dv,
call_glProgramUniformMatrix4x2fv,
call_glProgramUniformMatrix4x3dv,
call_glProgramUniformMatrix4x3fv,
call_glProvokingVertex,
call_glProvokingVertexEXT,
call_glPushAttrib,
call_glPushClientAttrib,
call_glPushGroupMarkerEXT,
call_glPushMatrix,
call_glPushName,
call_glQueryCounter,
call_glRasterPos2d,
call_glRasterPos2dv,
call_glRasterPos2f,
call_glRasterPos2fv,
call_glRasterPos2i,
call_glRasterPos2iv,
call_glRasterPos2s,
call_glRasterPos2sv,
call_glRasterPos3d,
call_glRasterPos3dv,
call_glRasterPos3f,
call_glRasterPos3fv,
call_glRasterPos3i,
call_glRasterPos3iv,
call_glRasterPos3s,
call_glRasterPos3sv,
call_glRasterPos4d,
call_glRasterPos4dv,
call_glRasterPos4f,
call_glRasterPos4fv,
call_glRasterPos4i,
call_glRasterPos4iv,
call_glRasterPos4s,
call_glRasterPos4sv,
call_glReadBuffer,
call_glReadPixels,
call_glRectd,
call_glRectdv,
call_glRectf,
call_glRectfv,
call_glRecti,
call_glRectiv,
call_glRects,
call_glRectsv,
call_glReleaseShaderCompiler,
call_glRenderMode,
call_glRenderbufferStorage,
call_glRenderbufferStorageEXT,
call_glRenderbufferStorageMultisample,
call_glRenderbufferStorageMultisampleEXT,
call_glResetHistogram,
call_glResetMinmax,
call_glResumeTransformFeedback,
call_glRotated,
call_glRotatef,
call_glSampleCoverage,
call_glSampleCoverageARB,
call_glSampleMaski,
call_glSamplerParameterIiv,
call_glSamplerParameterIuiv,
call_glSamplerParameterf,
call_glSamplerParameterfv,
call_glSamplerParameteri,
call_glSamplerParameteriv,
call_glScaled,
call_glScalef,
call_glScissor,
call_glScissorArrayv,
call_glScissorIndexed,
call_glScissorIndexedv,
call_glSecondaryColor3b,
call_glSecondaryColor3bEXT,
call_glSecondaryColor3bv,
call_glSecondaryColor3bvEXT,
call_glSecondaryColor3d,
call_glSecondaryColor3dEXT,
call_glSecondaryColor3dv,
call_glSecondaryColor3dvEXT,
call_glSecondaryColor3f,
call_glSecondaryColor3fEXT,
call_glSecondaryColor3fv,
call_glSecondaryColor3fvEXT,
call_glSecondaryColor3i,
call_glSecondaryColor3iEXT,
call_glSecondaryColor3iv,
call_glSecondaryColor3ivEXT,
call_glSecondaryColor3s,
call_glSecondaryColor3sEXT,
call_glSecondaryColor3sv,
call_glSecondaryColor3svEXT,
call_glSecondaryColor3ub,
call_glSecondaryColor3ubEXT,
call_glSecondaryColor3ubv,
call_glSecondaryColor3ubvEXT,
call_glSecondaryColor3ui,
call_glSecondaryColor3uiEXT,
call_glSecondaryColor3uiv,
call_glSecondaryColor3uivEXT,
call_glSecondaryColor3us,
call_glSecondaryColor3usEXT,
call_glSecondaryColor3usv,
call_glSecondaryColor3usvEXT,
call_glSecondaryColorPointer,
call_glSecondaryColorPointerEXT,
call_glSelectBuffer,
call_glSeparableFilter2D,
call_glSetFenceAPPLE,
call_glShadeModel,
call_glShaderBinary,
call_glShaderSource,
call_glShaderSourceARB,
call_glStencilFunc,
call_glStencilFuncSeparate,
call_glStencilFuncSeparateATI,
call_glStencilMask,
call_glStencilMaskSeparate,
call_glStencilOp,
call_glStencilOpSeparate,
call_glStencilOpSeparateATI,
call_glTestFenceAPPLE,
call_glTestObjectAPPLE,
call_glTexBuffer,
call_glTexCoord1d,
call_glTexCoord1dv,
call_glTexCoord1f,
call_glTexCoord1fv,
call_glTexCoord1i,
call_glTexCoord1iv,
call_glTexCoord1s,
call_glTexCoord1sv,
call_glTexCoord2d,
call_glTexCoord2dv,
call_glTexCoord2f,
call_glTexCoord2fv,
call_glTexCoord2i,
call_glTexCoord2iv,
call_glTexCoord2s,
call_glTexCoord2sv,
call_glTexCoord3d,
call_glTexCoord3dv,
call_glTexCoord3f,
call_glTexCoord3fv,
call_glTexCoord3i,
call_glTexCoord3iv,
call_glTexCoord3s,
call_glTexCoord3sv,
call_glTexCoord4d,
call_glTexCoord4dv,
call_glTexCoord4f,
call_glTexCoord4fv,
call_glTexCoord4i,
call_glTexCoord4iv,
call_glTexCoord4s,
call_glTexCoord4sv,
call_glTexCoordPointer,
call_glTexEnvf,
call_glTexEnvfv,
call_glTexEnvi,
call_glTexEnviv,
call_glTexGend,
call_glTexGendv,
call_glTexGenf,
call_glTexGenfv,
call_glTexGeni,
call_glTexGeniv,
call_glTexImage1D,
call_glTexImage2D,
call_glTexImage2DMultisample,
call_glTexImage3D,
call_glTexImage3DMultisample,
call_glTexParameterIiv,
call_glTexParameterIivEXT,
call_glTexParameterIuiv,
call_glTexParameterIuivEXT,
call_glTexParameterf,
call_glTexParameterfv,
call_glTexParameteri,
call_glTexParameteriv,
call_glTexStorage1D,
call_glTexStorage2D,
call_glTexStorage3D,
call_glTexSubImage1D,
call_glTexSubImage2D,
call_glTexSubImage3D,
call_glTextureBarrierNV,
call_glTextureRangeAPPLE,
call_glTransformFeedbackVaryings,
call_glTransformFeedbackVaryingsEXT,
call_glTranslated,
call_glTranslatef,
call_glUniform1d,
call_glUniform1dv,
call_glUniform1f,
call_glUniform1fARB,
call_glUniform1fv,
call_glUniform1fvARB,
call_glUniform1i,
call_glUniform1iARB,
call_glUniform1iv,
call_glUniform1ivARB,
call_glUniform1ui,
call_glUniform1uiEXT,
call_glUniform1uiv,
call_glUniform1uivEXT,
call_glUniform2d,
call_glUniform2dv,
call_glUniform2f,
call_glUniform2fARB,
call_glUniform2fv,
call_glUniform2fvARB,
call_glUniform2i,
call_glUniform2iARB,
call_glUniform2iv,
call_glUniform2ivARB,
call_glUniform2ui,
call_glUniform2uiEXT,
call_glUniform2uiv,
call_glUniform2uivEXT,
call_glUniform3d,
call_glUniform3dv,
call_glUniform3f,
call_glUniform3fARB,
call_glUniform3fv,
call_glUniform3fvARB,
call_glUniform3i,
call_glUniform3iARB,
call_glUniform3iv,
call_glUniform3ivARB,
call_glUniform3ui,
call_glUniform3uiEXT,
call_glUniform3uiv,
call_glUniform3uivEXT,
call_glUniform4d,
call_glUniform4dv,
call_glUniform4f,
call_glUniform4fARB,
call_glUniform4fv,
call_glUniform4fvARB,
call_glUniform4i,
call_glUniform4iARB,
call_glUniform4iv,
call_glUniform4ivARB,
call_glUniform4ui,
call_glUniform4uiEXT,
call_glUniform4uiv,
call_glUniform4uivEXT,
call_glUniformBlockBinding,
call_glUniformBufferEXT,
call_glUniformMatrix2dv,
call_glUniformMatrix2fv,
call_glUniformMatrix2fvARB,
call_glUniformMatrix2x3dv,
call_glUniformMatrix2x3fv,
call_glUniformMatrix2x4dv,
call_glUniformMatrix2x4fv,
call_glUniformMatrix3dv,
call_glUniformMatrix3fv,
call_glUniformMatrix3fvARB,
call_glUniformMatrix3x2dv,
call_glUniformMatrix3x2fv,
call_glUniformMatrix3x4dv,
call_glUniformMatrix3x4fv,
call_glUniformMatrix4dv,
call_glUniformMatrix4fv,
call_glUniformMatrix4fvARB,
call_glUniformMatrix4x2dv,
call_glUniformMatrix4x2fv,
call_glUniformMatrix4x3dv,
call_glUniformMatrix4x3fv,
call_glUniformSubroutinesuiv,
call_glUnlockArraysEXT,
call_glUnmapBuffer,
call_glUnmapBufferARB,
call_glUseProgram,
call_glUseProgramObjectARB,
call_glUseProgramStages,
call_glValidateProgram,
call_glValidateProgramARB,
call_glValidateProgramPipeline,
call_glVertex2d,
call_glVertex2dv,
call_glVertex2f,
call_glVertex2fv,
call_glVertex2i,
call_glVertex2iv,
call_glVertex2s,
call_glVertex2sv,
call_glVertex3d,
call_glVertex3dv,
call_glVertex3f,
call_glVertex3fv,
call_glVertex3i,
call_glVertex3iv,
call_glVertex3s,
call_glVertex3sv,
call_glVertex4d,
call_glVertex4dv,
call_glVertex4f,
call_glVertex4fv,
call_glVertex4i,
call_glVertex4iv,
call_glVertex4s,
call_glVertex4sv,
call_glVertexArrayParameteriAPPLE,
call_glVertexArrayRangeAPPLE,
call_glVertexAttrib1d,
call_glVertexAttrib1dARB,
call_glVertexAttrib1dv,
call_glVertexAttrib1dvARB,
call_glVertexAttrib1f,
call_glVertexAttrib1fARB,
call_glVertexAttrib1fv,
call_glVertexAttrib1fvARB,
call_glVertexAttrib1s,
call_glVertexAttrib1sARB,
call_glVertexAttrib1sv,
call_glVertexAttrib1svARB,
call_glVertexAttrib2d,
call_glVertexAttrib2dARB,
call_glVertexAttrib2dv,
call_glVertexAttrib2dvARB,
call_glVertexAttrib2f,
call_glVertexAttrib2fARB,
call_glVertexAttrib2fv,
call_glVertexAttrib2fvARB,
call_glVertexAttrib2s,
call_glVertexAttrib2sARB,
call_glVertexAttrib2sv,
call_glVertexAttrib2svARB,
call_glVertexAttrib3d,
call_glVertexAttrib3dARB,
call_glVertexAttrib3dv,
call_glVertexAttrib3dvARB,
call_glVertexAttrib3f,
call_glVertexAttrib3fARB,
call_glVertexAttrib3fv,
call_glVertexAttrib3fvARB,
call_glVertexAttrib3s,
call_glVertexAttrib3sARB,
call_glVertexAttrib3sv,
call_glVertexAttrib3svARB,
call_glVertexAttrib4Nbv,
call_glVertexAttrib4NbvARB,
call_glVertexAttrib4Niv,
call_glVertexAttrib4NivARB,
call_glVertexAttrib4Nsv,
call_glVertexAttrib4NsvARB,
call_glVertexAttrib4Nub,
call_glVertexAttrib4NubARB,
call_glVertexAttrib4Nubv,
call_glVertexAttrib4NubvARB,
call_glVertexAttrib4Nuiv,
call_glVertexAttrib4NuivARB,
call_glVertexAttrib4Nusv,
call_glVertexAttrib4NusvARB,
call_glVertexAttrib4bv,
call_glVertexAttrib4bvARB,
call_glVertexAttrib4d,
call_glVertexAttrib4dARB,
call_glVertexAttrib4dv,
call_glVertexAttrib4dvARB,
call_glVertexAttrib4f,
call_glVertexAttrib4fARB,
call_glVertexAttrib4fv,
call_glVertexAttrib4fvARB,
call_glVertexAttrib4iv,
call_glVertexAttrib4ivARB,
call_glVertexAttrib4s,
call_glVertexAttrib4sARB,
call_glVertexAttrib4sv,
call_glVertexAttrib4svARB,
call_glVertexAttrib4ubv,
call_glVertexAttrib4ubvARB,
call_glVertexAttrib4uiv,
call_glVertexAttrib4uivARB,
call_glVertexAttrib4usv,
call_glVertexAttrib4usvARB,
call_glVertexAttribDivisor,
call_glVertexAttribDivisorARB,
call_glVertexAttribI1i,
call_glVertexAttribI1iEXT,
call_glVertexAttribI1iv,
call_glVertexAttribI1ivEXT,
call_glVertexAttribI1ui,
call_glVertexAttribI1uiEXT,
call_glVertexAttribI1uiv,
call_glVertexAttribI1uivEXT,
call_glVertexAttribI2i,
call_glVertexAttribI2iEXT,
call_glVertexAttribI2iv,
call_glVertexAttribI2ivEXT,
call_glVertexAttribI2ui,
call_glVertexAttribI2uiEXT,
call_glVertexAttribI2uiv,
call_glVertexAttribI2uivEXT,
call_glVertexAttribI3i,
call_glVertexAttribI3iEXT,
call_glVertexAttribI3iv,
call_glVertexAttribI3ivEXT,
call_glVertexAttribI3ui,
call_glVertexAttribI3uiEXT,
call_glVertexAttribI3uiv,
call_glVertexAttribI3uivEXT,
call_glVertexAttribI4bv,
call_glVertexAttribI4bvEXT,
call_glVertexAttribI4i,
call_glVertexAttribI4iEXT,
call_glVertexAttribI4iv,
call_glVertexAttribI4ivEXT,
call_glVertexAttribI4sv,
call_glVertexAttribI4svEXT,
call_glVertexAttribI4ubv,
call_glVertexAttribI4ubvEXT,
call_glVertexAttribI4ui,
call_glVertexAttribI4uiEXT,
call_glVertexAttribI4uiv,
call_glVertexAttribI4uivEXT,
call_glVertexAttribI4usv,
call_glVertexAttribI4usvEXT,
call_glVertexAttribIPointer,
call_glVertexAttribIPointerEXT,
call_glVertexAttribL1d,
call_glVertexAttribL1dv,
call_glVertexAttribL2d,
call_glVertexAttribL2dv,
call_glVertexAttribL3d,
call_glVertexAttribL3dv,
call_glVertexAttribL4d,
call_glVertexAttribL4dv,
call_glVertexAttribLPointer,
call_glVertexAttribP1ui,
call_glVertexAttribP1uiv,
call_glVertexAttribP2ui,
call_glVertexAttribP2uiv,
call_glVertexAttribP3ui,
call_glVertexAttribP3uiv,
call_glVertexAttribP4ui,
call_glVertexAttribP4uiv,
call_glVertexAttribPointer,
call_glVertexAttribPointerARB,
call_glVertexBlendARB,
call_glVertexPointer,
call_glViewport,
call_glViewportArrayv,
call_glViewportIndexedf,
call_glViewportIndexedfv,
call_glWaitSync,
call_glWeightPointerARB,
call_glWeightbvARB,
call_glWeightdvARB,
call_glWeightfvARB,
call_glWeightivARB,
call_glWeightsvARB,
call_glWeightubvARB,
call_glWeightuivARB,
call_glWeightusvARB,
call_glWindowPos2d,
call_glWindowPos2dARB,
call_glWindowPos2dv,
call_glWindowPos2dvARB,
call_glWindowPos2f,
call_glWindowPos2fARB,
call_glWindowPos2fv,
call_glWindowPos2fvARB,
call_glWindowPos2i,
call_glWindowPos2iARB,
call_glWindowPos2iv,
call_glWindowPos2ivARB,
call_glWindowPos2s,
call_glWindowPos2sARB,
call_glWindowPos2sv,
call_glWindowPos2svARB,
call_glWindowPos3d,
call_glWindowPos3dARB,
call_glWindowPos3dv,
call_glWindowPos3dvARB,
call_glWindowPos3f,
call_glWindowPos3fARB,
call_glWindowPos3fv,
call_glWindowPos3fvARB,
call_glWindowPos3i,
call_glWindowPos3iARB,
call_glWindowPos3iv,
call_glWindowPos3ivARB,
call_glWindowPos3s,
call_glWindowPos3sARB,
call_glWindowPos3sv,
call_glWindowPos3svARB,
};
