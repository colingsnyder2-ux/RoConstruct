// Link-only phantom definitions: analog-only vtable slot-0 names from
// src/2008-06/004e81d0.cpp (mining analog). No exe function bears these names
// (identity registry has zero ?function@ entries); the analog obj in
// pre5961_pre5871_unplaced.lib defines vtables referencing them. Empty bodies
// (ret) are placeholders so the link closes; NOT recovered original bodies.
struct Base {
    virtual void function();
};
struct TextureBase {
    virtual void function();
};
struct Texture {
    virtual void function();
};
void Base::function() {}
void TextureBase::function() {}
void Texture::function() {}
