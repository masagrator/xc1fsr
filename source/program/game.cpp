#include "game.hpp"
#include "lib.hpp"

namespace game {
    uintptr_t Main() { return exl::util::modules::GetTargetStart(); }

    namespace {
        template<typename R, typename... A> R Call(uintptr_t offset, A... args) {
            return reinterpret_cast<R (*)(A...)>(Main() + offset)(args...);
        }
    }

    bool BuildMatches() {   // Reference 19.1
        for (const CodeWord& c : kBuildCheck) if (At<uint32_t>(c.offset) != c.word) return false;
        return true;
    }
    void* DrManInstance() { return Call<void*>(DrMan_Get); }
    uint32_t CurrentEventId() { if (!Ported(GameEvent_Instance)) return 0; const void* e = At<void*>(GameEvent_Instance); return e ? Field<uint32_t>(e, GameEvent_CurrentId) : 0; }
    int EventCategory(uint32_t id) { return id && Ported(DataEvent_GetEventType) ? (int)(Call<uint32_t>(DataEvent_GetEventType, id) & 0xFF) : 0; }

    NVNcommandBuffer* CurrentCommandBuffer() {
        void* ctx = At<void*>(GrlibContextPtr);
        if (!ctx) return nullptr;
        return Field<NVNcommandBuffer*>(ctx, GrlibCtx_CommandBuffer);
    }

    const NVNtexture* TextureOf(const void* pixlRenderTarget) {
        if (!pixlRenderTarget) return nullptr;
        const void* buffer = Field<const void*>(pixlRenderTarget, PixlRT_TexBuff);
        if (!buffer) return nullptr;
        return Field<const NVNtexture*>(buffer, TexBuff_Texture);
    }

    void* PixlMan(const TMAA* t) { return Field<void*>(t->drMan, DrMan_PixlMan); }
    void* GetPixlObj(void* pixlMan, int index) { return Call<void*>(PixlMan_GetPixlObj, pixlMan, index); }
    void* GetDeactivePixlObj(void* pixlMan, int index) { return Call<void*>(PixlMan_GetDeactivePixlObj, pixlMan, index); }
    void* GetDepthObj(void* pixlMan) { return Call<void*>(PixlMan_GetDepthObj, pixlMan); }
    void* GetResponsiveAAMask(void* pixlMan) { return Call<void*>(PixlMan_GetResponsiveAAMask, pixlMan); }

    const NVNtexture* DepthTexture(void* pixlMan) {
        void* depth = GetDepthObj(pixlMan);
        if (!depth) return nullptr;
        const void* buffer = Field<const void*>(depth, DepthObj_TexBuff);
        if (!buffer) return nullptr;
        return Field<const NVNtexture*>(buffer, TexBuff_Texture);
    }

    const void* View(const TMAA* t) {
        const void* holder = Field<const void*>(t->drMan, DrMan_ViewObj);
        if (!holder) return nullptr;
        return Field<const void*>(holder, 0x10);
    }
}
