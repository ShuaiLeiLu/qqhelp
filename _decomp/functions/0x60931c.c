// rea decompile_all
// name: FUN_0060931c
// address: 0x60931c
// body: available
// range: 0x60931c-0x60947a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x60933c (push 0x60947b followed by fs-segment stack chaining); handler 0x60947b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0060931c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *in_FS_OFFSET;
  byte bVar7;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  bVar7 = 0;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  puStack_2c = &LAB_0060947b;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_8 = param_3;
  cVar2 = FUN_00608c90(param_1,param_2,param_3);
  if (cVar2 != '\0') {
    if (*(uint *)(param_1 + 8) < 0xd) {
      FUN_004077e0(PTR_PTR_00786d30,&local_c);
      FUN_0060c364(*(undefined4 *)(param_1 + 0xc),PTR_DAT_0060758c,local_c);
    }
    else {
      puVar5 = (undefined4 *)(param_1 + 0x458 + (uint)bVar7 * -8);
      puVar4 = *(undefined4 **)(param_1 + 4) + (uint)bVar7 * -2 + 1;
      *(undefined4 *)(param_1 + 0x454) = **(undefined4 **)(param_1 + 4);
      puVar6 = puVar5 + (uint)bVar7 * -2 + 1;
      *puVar5 = *puVar4;
      *puVar6 = puVar4[(uint)bVar7 * -2 + 1];
      *(undefined1 *)(puVar6 + (uint)bVar7 * -2 + 1) =
           *(undefined1 *)(puVar4 + (uint)bVar7 * -2 + 1 + (uint)bVar7 * -2 + 1);
      uVar3 = FUN_0060834c(*(undefined4 *)(param_1 + 0x454));
      *(undefined4 *)(param_1 + 0x454) = uVar3;
      uVar3 = FUN_0060834c(*(undefined4 *)(param_1 + 0x458));
      *(undefined4 *)(param_1 + 0x458) = uVar3;
      if ((*(uint *)(param_1 + 0x454) < 0x10000) && (*(uint *)(param_1 + 0x458) < 0x10000)) {
        if (*(char *)(param_1 + 0x45e) == '\0') {
          if ((*(char *)(param_1 + 0x460) == '\0') || (*(char *)(param_1 + 0x460) == '\x01')) {
            *(undefined1 *)(*(int *)(param_1 + 0xc) + 0x134) = *(undefined1 *)(param_1 + 0x460);
            FUN_00609560(param_1);
          }
          else {
            FUN_004077e0(PTR_PTR_00786974,&local_18);
            FUN_0060c364(*(undefined4 *)(param_1 + 0xc),PTR_DAT_006078f4,local_18);
          }
        }
        else {
          FUN_004077e0(PTR_PTR_0078680c,&local_14);
          FUN_0060c364(*(undefined4 *)(param_1 + 0xc),PTR_DAT_00607890,local_14);
        }
      }
      else {
        FUN_004077e0(PTR_PTR_00786cd4,&local_10);
        FUN_0060c364(*(undefined4 *)(param_1 + 0xc),PTR_DAT_006077cc,local_10);
      }
    }
  }
  puVar1 = puStack_2c;
  *in_FS_OFFSET = param_4;
  puStack_2c = &LAB_00609482;
  uStack_30 = 0x60947a;
  FUN_00405300(&local_18,4,puVar1);
  return;
}

