# Graphics stack

The revisions that a guest's Vulkan and OpenGL calls pass through, and the
program that shows the frames. The `elfuse` and `vm` configurations use the same
revisions. A field marked *pending* is not known yet.

## Revisions

*Pending: nothing is pinned yet.* The middle column is what the test runs up to
2026-12-22 used.

| Part | Test runs | Pinned |
|---|---|---|
| Mesa in the guest (Venus, Zink) | Debian 26.2.8-2 | *pending* |
| virglrenderer on the Mac | `48bea0935e1aa258b8045825b87d9948fc9f39dd` plus two local patches | *pending* |
| Host Vulkan driver | KosmicKrisp, the build inside UTM 5.0.9 (Mesa 26.3.0-devel, `eed3e1d9bf`) | *pending*: needs a build of our own |

The host driver is KosmicKrisp and not MoltenVK, because Zink requires the
`nullDescriptor` feature, which MoltenVK v1.4.2 does not report.

The two local virglrenderer patches:

| Patch | Size | Why |
|---|---|---|
| Shared memory in the vtest server on macOS | 20 lines added, 6 removed | macOS has no `memfd_create`, so the server refuses Venus |
| Frame handle | 55 lines added | A frame reaches the presenter as a memory handle and is not copied |

## GPU device in the guest

*Pending: the render node is not built.* Until it exists, Venus reaches
virglrenderer over the vtest socket (`VN_DEBUG=vtest`).

## Presenter

| Field | Value |
|---|---|
| Presenter | Wilco, a Wayland compositor that runs on the Mac and shows guest frames in a native macOS window |
| Source location | *pending* |
| Guest frame source | the guest's Wayland surfaces; a frame arrives as a memory handle over `zwp_linux_dmabuf_v1` |

## Results

| Check | Log | Result |
|---|---|---|
| `vkcube --c 600 --validate` | `results/graphics/vkcube.log` | *pending* |
| `glxinfo -B`, `timeout 20 glxgears` | `results/graphics/glxgears.log` | *pending* |
| `vkcube --c 600 --present_mode 2` leaves 600 lines | `results/graphics/presented.log` | *pending* |
