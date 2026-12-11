// rea decompile_all
// name: FUN_005e071c
// address: 0x5e071c
// body: available
// range: 0x5e071c-0x5e0983 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e075c (push 0x5e0984 followed by fs-segment stack chaining); handler 0x5e0984 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e071c(int param_1,int *param_2,int *param_3,undefined4 *param_4)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined2 extraout_var;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  int *piVar7;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  int local_28;
  bool local_23;
  short local_22;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int *local_c;
  undefined4 local_8;
  
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_44 = (undefined1 *)0x5e0749;
  local_c = param_3;
  local_8 = param_2;
  FUN_00407374(param_2);
  puStack_44 = (undefined1 *)0x5e0751;
  FUN_00407374(local_c);
  puStack_48 = &LAB_005e0984;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_004052dc(param_4);
  FUN_00406b60(&local_1c,PTR_DAT_005952f4);
  FUN_00406b60(&local_20,PTR_DAT_0059531c);
  if (param_1 != 0) {
    FUN_0059577c(&local_8,7);
    FUN_0059577c(&local_c,1);
    piVar7 = &local_20;
    uVar3 = FUN_0040559c(param_1);
    uVar4 = FUN_0040579c(param_1);
    (**(code **)(*local_c + 0x5c))(local_c,uVar4,uVar3,piVar7);
    uVar3 = (**(code **)(*local_8 + 0x6c))(local_8,2);
    FUN_00406a34(&local_1c,PTR_DAT_005952f4,1,uVar3);
    iVar6 = 0;
    while( true ) {
      iVar5 = FUN_00406858(local_20);
      if (iVar5 <= iVar6) break;
      local_22 = *(short *)(local_20 + iVar6 * 2);
      if (local_22 == 0x20) {
        FUN_004055a4(param_4,&DAT_005e099c);
        iVar6 = iVar6 + 1;
      }
      else {
        cVar2 = FUN_005b02c4(DAT_007826f8,CONCAT22(extraout_var,local_22));
        if (cVar2 == '\0') {
          local_14 = FUN_005b01c4(local_20,iVar6);
          local_18 = (**(code **)(*local_8 + 0x28))(local_8,local_20,iVar6,0,&local_1c,local_14);
          local_23 = 0 < local_18;
          if (((local_23) && (local_22 != 0x3f)) && (-1 < local_18 + -1)) {
            local_10 = 0;
            local_28 = local_18;
            do {
              if (*(char *)(local_1c + local_10) == '?') {
                local_23 = false;
                break;
              }
              local_10 = local_10 + 1;
              local_28 = local_28 + -1;
            } while (local_28 != 0);
          }
          if (local_23 == false) {
            local_10 = FUN_005b02f4(local_20,iVar6);
            FUN_0040d0a8(local_10,&local_34);
            FUN_0040565c(param_4,4);
          }
          else if (-1 < local_18 + -1) {
            local_10 = 0;
            local_28 = local_18;
            do {
              FUN_0040d1bc(*(undefined1 *)(local_1c + local_10),2,&local_30,&DAT_005e09a8,*param_4);
              FUN_0040565c(param_4,3);
              local_10 = local_10 + 1;
              local_28 = local_28 + -1;
            } while (local_28 != 0);
            local_28 = 0;
          }
          iVar6 = iVar6 + local_14;
        }
        else {
          FUN_004054c4(&local_2c,(undefined1)local_22);
          FUN_004055a4(param_4,local_2c);
          iVar6 = iVar6 + 1;
        }
      }
    }
  }
  puVar1 = puStack_44;
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = &LAB_005e098b;
  puStack_48 = (undefined1 *)0x5e0954;
  FUN_00405300(&local_34,3,puVar1);
  puStack_48 = (undefined1 *)0x5e0962;
  FUN_00406b60(&local_20,PTR_DAT_0059531c);
  puStack_48 = (undefined1 *)0x5e0970;
  FUN_00406b60(&local_1c,PTR_DAT_005952f4);
  puStack_48 = (undefined1 *)0x5e0983;
  FUN_00405f54(&local_c,PTR_DAT_00595348,2);
  return;
}

