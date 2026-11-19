// An empty unit: only the shared prefix's statics and their initializer.
// NONMATCHING (link only): the code matches, but nothing references this
// object, so the REL link (-strip_partial) drops it; its local __sinit cannot
// be FORCEACTIVE. The original's assembly stays linked.
