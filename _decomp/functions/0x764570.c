// rea decompile_all
// name: FUN_00764570
// address: 0x764570
// body: available
// range: 0x764570-0x7647eb inclusive
// range: 0x76480a-0x764810 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x764587 (push 0x764800 followed by fs-segment stack chaining); handler 0x764800 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x764595 (push 0x7647ec followed by fs-segment stack chaining); handler 0x7647ec lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00764570(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  code *pcStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_20 = &LAB_00764800;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_2c = &LAB_007647ec;
  pcStack_30 = (code *)*in_FS_OFFSET;
  *in_FS_OFFSET = &pcStack_30;
  if (*(char *)(*(int *)PTR_DAT_0078692c + 0x154) == '\0') {
    if ((*(char *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x18 +
                  *(int *)(param_1 + 0x828) * 0x68) == '\0') ||
       (PTR_DAT_00786bb0
        [*(int *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + *(int *)(param_1 + 0x828) * 0x68)] ==
        '\0')) {
      if (*(char *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x18 +
                   *(int *)(param_1 + 0x828) * 0x68) == '\0') {
        FUN_006fe818(*(undefined4 *)PTR_DAT_0078692c);
      }
      else {
        puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
        puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
        FUN_0072c9ec(*(undefined4 *)PTR_DAT_0078692c,
                     *(undefined4 *)
                      (*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + *(int *)(param_1 + 0x828) * 0x68)
                    );
      }
      iVar2 = FUN_007003e0(*(undefined4 *)PTR_DAT_0078692c,0x28);
      cVar1 = FUN_006fe88c(*(undefined4 *)PTR_DAT_0078692c,0x28,0x28);
      if (cVar1 == '\0') {
        FUN_006f94d8(*(undefined4 *)PTR_DAT_0078692c,0x28,0x4b);
        FUN_006fc5f0(*(undefined4 *)PTR_DAT_0078692c);
      }
      else {
        *(int *)(iVar2 + 4) = *(int *)(iVar2 + 4) + -1;
      }
      iVar2 = *(int *)(param_1 + 0x828);
      if (*(char *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x18 + iVar2 * 0x68) == '\0') {
        FUN_006fdf84(*(undefined4 *)PTR_DAT_0078692c,0x28,iVar2);
      }
      else {
        FUN_0072c0c0(*(undefined4 *)PTR_DAT_0078692c,0x28,
                     *(undefined4 *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + iVar2 * 0x68));
      }
      *in_FS_OFFSET = pcStack_30;
      puStack_28 = &DAT_007647f6;
      puStack_2c = (undefined1 *)0x764739;
      cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 0x10) + 0x2c))
                        (*(int **)(*(int *)PTR_DAT_00786530 + 0x10),u_NCToday_FreshExp_00764818);
      puStack_2c = (undefined1 *)param_1;
      if (cVar1 == '\0') {
        pcStack_30 = FUN_00764570;
        FUN_00582888(0,0,1,0,0);
      }
      else {
        pcStack_30 = FUN_00764570;
        FUN_005828e4();
        puStack_2c = (undefined1 *)0x76477a;
        FUN_0075f16c(param_1,&LAB_00764844,0xff);
        puStack_2c = (undefined1 *)0x76478e;
        cVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_00786530 + 4) + 0x2c))
                          (*(int **)(*(int *)PTR_DAT_00786530 + 4),u_AutoNCFreshExpOnly_0076485c);
        if (cVar1 != '\0') {
          if (*(char *)(*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) + 0x18 +
                       *(int *)(param_1 + 0x828) * 0x68) == '\0') {
            puStack_2c = (undefined1 *)0x7647de;
            FUN_006fe818(*(undefined4 *)PTR_DAT_0078692c);
          }
          else {
            puStack_2c = (undefined1 *)0x7647d0;
            FUN_0072c9ec(*(undefined4 *)PTR_DAT_0078692c,
                         *(undefined4 *)
                          (*(int *)(*(int *)PTR_DAT_0078692c + 0xa0) +
                          *(int *)(param_1 + 0x828) * 0x68));
          }
        }
        puStack_2c = (undefined1 *)0x7647eb;
        (**(code **)**(undefined4 **)PTR_DAT_0078692c)(*(undefined4 **)PTR_DAT_0078692c,0);
      }
      return;
    }
    *(undefined1 *)(param_1 + 0x824) = 0;
    puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00404cfc();
    *in_FS_OFFSET = uStack_24;
  }
  else {
    *(undefined1 *)(param_1 + 0x824) = 0;
    puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00404cfc();
    *in_FS_OFFSET = uStack_24;
  }
  return;
}

