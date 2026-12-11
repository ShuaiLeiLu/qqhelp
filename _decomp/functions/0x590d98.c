// rea decompile_all
// name: FUN_00590d98
// address: 0x590d98
// body: available
// range: 0x590d98-0x590fa8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x590db5 (push 0x590fa9 followed by fs-segment stack chaining); handler 0x590fa9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00590d98(int *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  byte bVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar5;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_28 [2];
  byte local_20 [4];
  undefined1 local_1c;
  undefined4 *local_18;
  undefined1 local_14;
  undefined4 local_10;
  undefined4 local_c;
  byte local_5;
  
  puStack_34 = local_20 + 0x1c;
  local_c = 0;
  local_10 = 0;
  puStack_38 = &LAB_00590fa9;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_5 = 0x11;
  cVar2 = FUN_00590834(param_1);
  if ((char)param_1[0x14] == '\0') {
    if (cVar2 == '!') {
      uVar4 = FUN_00590834(param_1);
      bVar3 = FUN_005907e8(param_1,uVar4);
      if (bVar3 < 0x65) {
        if (bVar3 == 100) {
          cVar2 = FUN_005902f4(param_1,s_octype_00590fd4);
          if (cVar2 != '\0') {
            local_5 = 8;
          }
          goto LAB_00590f8e;
        }
        if (bVar3 == 0x2d) {
          cVar2 = FUN_005902f4(param_1,&DAT_00591024);
          if (cVar2 != '\0') {
            local_5 = 3;
          }
          goto LAB_00590f8e;
        }
        if (bVar3 == 0x5b) {
          cVar2 = FUN_005902f4(param_1,s_cdata__00590fc4);
          if (cVar2 != '\0') {
            local_5 = 4;
          }
          goto LAB_00590f8e;
        }
        if (bVar3 == 0x61) {
          cVar2 = FUN_005902f4(param_1,s_ttlist_00591004);
          if (cVar2 != '\0') {
            local_5 = 10;
          }
          goto LAB_00590f8e;
        }
      }
      else {
        if (bVar3 == 0x65) {
          cVar2 = FUN_005902f4(param_1,s_lement_00590fe4);
          if (cVar2 != '\0') {
            local_5 = 9;
          }
          cVar2 = FUN_005902f4(param_1,s_ntity_00590ff4);
          if (cVar2 != '\0') {
            local_5 = 0xb;
          }
          goto LAB_00590f8e;
        }
        if (bVar3 == 0x6e) {
          cVar2 = FUN_005902f4(param_1,s_otation_00591014);
          if (cVar2 != '\0') {
            local_5 = 0xc;
          }
          goto LAB_00590f8e;
        }
      }
      puVar5 = &local_c;
      FUN_004077e0(&PTR_DAT_00588ff4,&local_10);
      uVar4 = local_10;
      local_1c = 2;
      local_20[0] = bVar3;
      local_28[0] = FUN_00590770(param_1);
      local_18 = local_28;
      local_14 = 0x10;
      FUN_0040e878(uVar4,local_20,1,puVar5);
      (**(code **)(*param_1 + 0xc))(param_1,param_1,3,local_c);
    }
    else if (cVar2 == '/') {
      local_5 = 0x10;
    }
    else if (cVar2 == '?') {
      cVar2 = FUN_005902f4(param_1,&PTR_DAT_00591030);
      if (cVar2 == '\0') {
        local_5 = 0xd;
      }
      else {
        cVar2 = FUN_005902f4(param_1,s__stylesheet_0059103c);
        if (cVar2 == '\0') {
          local_5 = 6;
        }
        else {
          local_5 = 7;
        }
      }
    }
    else {
      local_5 = 0;
      FUN_00590830(param_1);
    }
  }
LAB_00590f8e:
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_00590fb0;
  puStack_38 = (undefined1 *)0x590fa8;
  FUN_00405300(&local_10,2,puVar1);
  return;
}

