// rea decompile_all
// name: FUN_00634770
// address: 0x634770
// body: available
// range: 0x634770-0x63483d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x634792 (push 0x63483e followed by fs-segment stack chaining); handler 0x63483e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00634770(int param_1,int param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_130;
  undefined4 uStack_12c;
  undefined1 *puStack_128;
  undefined1 *puStack_124;
  undefined4 local_118;
  undefined1 local_114 [256];
  int local_14;
  undefined1 local_10;
  undefined1 *local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_124 = auStack_7 + 3;
  local_118 = 0;
  puStack_128 = &LAB_0063483e;
  uStack_12c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_12c;
  puVar1 = auStack_7 + 3;
  if (param_2 != 0) {
    uStack_130 = 0x6347a3;
    iVar3 = FUN_0040ca18(param_2,*(undefined4 *)(param_1 + 0xc));
    puVar1 = puStack_124;
    if (iVar3 != 0) {
      uStack_130 = 0x6347b5;
      cVar2 = FUN_00404544(*(undefined4 *)(param_1 + 4),PTR_PTR_0062ea54);
      puVar1 = puStack_124;
      if (cVar2 != '\0') {
        uStack_130 = 0x6347c3;
        iVar3 = FUN_00634a1c(*(undefined4 *)(param_1 + 4),param_2);
        puVar1 = puStack_124;
        if (-1 < iVar3) {
          uStack_130 = 0;
          local_10 = 0xb;
          local_14 = param_2;
          FUN_004042fc(**(undefined4 **)(param_1 + 4),local_114);
          local_c = local_114;
          local_8 = 4;
          FUN_004077e0(PTR_PTR_00786fbc,&local_118);
          FUN_006341e0(local_118,&local_14,1);
          puVar1 = puStack_124;
        }
      }
    }
  }
  puStack_124 = puVar1;
  FUN_00405330(param_1 + 0xc,param_2);
  FUN_00429988(param_1,param_2);
  puVar1 = puStack_128;
  *in_FS_OFFSET = uStack_130;
  puStack_128 = &LAB_00634845;
  uStack_12c = 0x63483d;
  FUN_004052dc(&local_118,uStack_130,puVar1);
  return;
}

