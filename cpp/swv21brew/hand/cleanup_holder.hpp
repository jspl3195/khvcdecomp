/*
 * cleanup_holder.hpp - the engine's cleanup holder, a template the original compiler instantiated once per
 * held type: swvCleanupHolder_Release (0x01038730), _Release_2 .. _4 and swvCleanupHolder_Destroy
 * (0x01029B64), _Destroy_2 .. _7 in the listing are its instances (see README.md, "Run-time code").
 *
 * A holder is a local of its function: it keeps the object the function just made and pushed on the
 * cleanup stack (swv::cleanupStack()->push), so a throw (swv::throwError, longjmp) still destroys it.
 * release() hands the object over (popped from the cleanup stack, the holder emptied); destroy() is what
 * the compiler ran at the end of the holder's scope: a still-held object is popped and deleted. The
 * listing's explicit swvCleanupHolder_Destroy(&holder, 0) calls stay as destroy() calls, where the
 * original placed them; the destructor then finds nothing.
 *
 * Hand-written: tools/cpp_convert_swv.py --emit leaves this directory alone.
 */
#ifndef SWV_CLEANUP_HOLDER_HPP
#define SWV_CLEANUP_HOLDER_HPP

template <class T> class CleanupHolder {
public:
    CleanupHolder() : object(NULL) {}
    CleanupHolder(T *o) : object(o) {}
    ~CleanupHolder() { destroy(); }
    CleanupHolder &operator=(T *o) { object = o; return *this; }
    operator T *() const { return object; }
    T *operator->() const { return object; }
    T *release()   /* swvCleanupHolder_Release: pops the object from the cleanup stack and hands it over */
    {
        T *o = NULL;
        if (object != NULL) {
            swv::cleanupPop(object);
            o = object;
            object = NULL;
        }
        return o;
    }
    void destroy()   /* swvCleanupHolder_Destroy(holder, 0): a still-held object is popped and deleted */
    {
        if (object != NULL) {
            swv::cleanupStack()->pop(object);
            if (object != NULL)
                delete object;
            object = NULL;
        }
    }
    T *object;
};

#endif /* SWV_CLEANUP_HOLDER_HPP */
