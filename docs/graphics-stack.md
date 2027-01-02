# Graphics stack

The revisions that a guest's Vulkan and OpenGL calls pass through, and the
program that shows the frames. The `elfuse` and `vm` configurations use the same
revisions. A field marked *pending* is not known yet.

## Revisions

The host Vulkan driver and its loader are pinned; the other parts are *pending*.
The middle column is what the test runs up to 2026-12-22 used, with one
addition: the third virglrenderer patch, in use since 2027-01-02.

| Part | Test runs | Pinned |
|---|---|---|
| Mesa in the guest (Venus, Zink) | Debian 26.2.8-2 | *pending* |
| virglrenderer on the Mac | `48bea0935e1aa258b8045825b87d9948fc9f39dd` plus three local patches | *pending* |
| libkrun, in the `vm` configuration | 1.19.8 plus one local patch | *pending* |
| Host Vulkan driver | KosmicKrisp, the build inside UTM 5.0.9 (Mesa 26.3.0-devel, `eed3e1d9bf`) | KosmicKrisp from Mesa 26.3.3, `fdf425f62482414d8de33b623f2519819b5cb6a0` (tag `mesa-26.3.3`), built from source without patches |
| Vulkan loader on the Mac | the build inside UTM 5.0.9 | `664d675319b3b59671709f9af46563ac65a51e6b` (Vulkan-Loader, tag `vulkan-sdk-1.4.370.0`), built from source without patches |

The host driver is KosmicKrisp and not MoltenVK, because Zink requires the
`nullDescriptor` feature, which MoltenVK v1.4.2 does not report.

The driver is built with these Mesa options. The build needs LLVM 22,
SPIRV-LLVM-Translator, SPIRV-Tools and libclc; the finished driver links none of
them.

    meson setup build --buildtype=release -Db_ndebug=true -Dplatforms=macos \
        -Dvulkan-drivers=kosmickrisp -Dgallium-drivers= -Dopengl=false \
        -Dzstd=disabled

The three local virglrenderer patches:

| Patch | Size | Why |
|---|---|---|
| Shared memory in the vtest server on macOS | 20 lines added, 6 removed | macOS has no `memfd_create`, so the server refuses Venus |
| Frame handle | 55 lines added | A frame reaches the presenter as a memory handle and is not copied |
| Plain pipe for each fence in the vtest server | 57 lines added, 40 removed | The server made and deleted a named pipe in the file system for every fence, while the guest waited. Only the `elfuse` configuration uses this server; in `vm`, libkrun loads virglrenderer as a library |

The local libkrun patch adds 19 lines and removes 3. With it, libkrun loads the
virglrenderer of the table, where the stock build brings its own.

## GPU device in the guest

The render node `/dev/dri/renderD128` is on elfuse `main` since `22be4209`,
merged on 2026-12-28 as
[#649](https://github.com/sysprog21/elfuse/pull/649). It forwards the guest's
requests over the vtest socket to virglrenderer, which runs in a process of its
own. Without the node, Venus opens that socket itself (`VN_DEBUG=vtest`).

## Presenter

| Field | Value |
|---|---|
| Presenter | Wilco, a Wayland compositor that runs on the Mac and shows guest frames in a native macOS window |
| Source location | the private repository `sysprog21/wilco`, branch `uncapped`, revision `43ae2a2300ab6492ccff12271de1b75a99efbfbe` |
| Guest frame source | the guest's Wayland surfaces; a frame arrives as a memory handle over `zwp_linux_dmabuf_v1` |

## Results

| Check | Log | Result |
|---|---|---|
| `vkcube --c 600 --validate` | `results/graphics/vkcube.log` | *pending* |
| `glxinfo -B`, `timeout 20 glxgears` | `results/graphics/glxgears.log` | *pending* |
| `vkcube --c 600 --present_mode 2` leaves 600 lines | `results/graphics/presented.log` | 600 lines, exit status 0, on 2026-12-20. This run used MoltenVK and no render node; a run on the pinned driver is *pending* |
