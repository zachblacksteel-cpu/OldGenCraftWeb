// Emscripten pre-run hook: restore worlds and uploaded assets before C++ main().
var Module = typeof Module !== "undefined" ? Module : {};
Module.preRun = Module.preRun || [];
Module.preRun.push(function () {
  var dependency = "oldgencraft-idbfs";
  addRunDependency(dependency);
  try {
    if (!FS.analyzePath("/persistent").exists) FS.mkdir("/persistent");
    FS.mount(IDBFS, { autoPersist: true }, "/persistent");
    FS.syncfs(true, function (error) {
      if (error) console.error("OldGenCraft: could not restore browser saves:", error);
      removeRunDependency(dependency);
    });
  } catch (error) {
    console.error("OldGenCraft: browser storage initialization failed:", error);
    removeRunDependency(dependency);
  }
});
