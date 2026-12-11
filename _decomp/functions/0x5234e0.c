// rea decompile_all
// name: FUN_005234e0
// address: 0x5234e0
// body: available
// range: 0x5234e0-0x523745 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x523502 (push 0x523746 followed by fs-segment stack chaining); handler 0x523746 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005234e0(undefined4 param_1,int param_2,char param_3,undefined4 param_4,int param_5,
                 char param_6,int param_7,undefined4 param_8,int *param_9)

{
  char cVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  byte bVar3;
  int aiStackY_17fc [1513];
  undefined4 in_stack_ffffffac;
  int *piVar4;
  int *piVar5;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined1 local_30 [16];
  int local_20;
  int local_1c [4];
  char local_9;
  int local_8;
  
  bVar3 = 0;
  puStack_40 = (undefined1 *)(local_1c + 6);
  piVar5 = local_1c + 6;
  piVar4 = local_1c + 6;
  puStack_44 = &LAB_00523746;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  if (param_2 != 0) {
    local_9 = param_3;
    local_8 = param_1;
    cVar1 = FUN_00407c0c(param_9);
    if (cVar1 == '\0') {
      if (param_5 == 0) {
        param_5 = *(int *)PTR_DAT_00786e3c;
      }
      if (param_5 == 0) {
        iVar2 = FUN_0043b8dc(local_8);
        FUN_00523120(local_8,param_2,local_9,*(undefined4 *)(*(int *)(iVar2 + 0xc) + 0x18),param_8,
                     param_9,piVar4);
        in_stack_ffffffac = param_8;
      }
      else {
        piVar4 = param_9 + (uint)bVar3 * -2 + 1;
        local_20 = *param_9;
        local_1c[(uint)bVar3 * -2] = *piVar4;
        local_1c[(uint)bVar3 * -2 + (uint)bVar3 * -2 + 1] = piVar4[(uint)bVar3 * -2 + 1];
        (local_1c + (uint)bVar3 * -2 + (uint)bVar3 * -2 + 1)[(uint)bVar3 * -2 + 1] =
             (piVar4 + (uint)bVar3 * -2 + 1)[(uint)bVar3 * -2 + 1];
        cVar1 = FUN_005606e4(param_5,param_7);
        if (cVar1 == '\0') {
          piVar4 = &local_20;
          iVar2 = FUN_0043b8dc(local_8);
          FUN_00523120(local_8,param_2,local_9,*(undefined4 *)(*(int *)(iVar2 + 0xc) + 0x18),param_8
                       ,piVar4,piVar5);
          in_stack_ffffffac = param_8;
        }
        else {
          if ((param_6 == '\0') || (*(int *)(*(int *)(param_5 + 0x7894) + 8 + param_7 * 300) < 1)) {
            local_1c[3] = 0;
          }
          else {
            local_1c[3] = 1;
          }
          if (local_9 != '\0') {
            iVar2 = *(int *)(*(int *)(param_5 + 0x7894) + param_7 * 300 + 0x14 + local_1c[3] * 0x38)
            ;
            if (iVar2 != -1) {
              FUN_00407b64(local_20 + -1,local_1c[0],local_1c[1] + -1,local_30,local_1c[2]);
              FUN_00523120(local_8,param_2,1,iVar2,param_8,local_30,local_1c + 6);
            }
            iVar2 = *(int *)(*(int *)(param_5 + 0x7894) + param_7 * 300 + 0x18 + local_1c[3] * 0x38)
            ;
            if (iVar2 != -1) {
              FUN_00407b64(local_20,local_1c[0] + -1,local_1c[1],local_30,local_1c[2] + -1);
              FUN_00523120(local_8,param_2,1,iVar2,param_8,local_30,local_1c + 6);
            }
            iVar2 = *(int *)(*(int *)(param_5 + 0x7894) + param_7 * 300 + 0x1c + local_1c[3] * 0x38)
            ;
            if (iVar2 != -1) {
              FUN_00407b64(local_20 + 1,local_1c[0],local_1c[1] + 1,local_30,local_1c[2]);
              FUN_00523120(local_8,param_2,1,iVar2,param_8,local_30,local_1c + 6);
            }
            iVar2 = *(int *)(*(int *)(param_5 + 0x7894) + param_7 * 300 + 0x20 + local_1c[3] * 0x38)
            ;
            if (iVar2 != -1) {
              FUN_00407b64(local_20,local_1c[0] + 1,local_1c[1],local_30,local_1c[2] + 1);
              FUN_00523120(local_8,param_2,1,iVar2,param_8,local_30,local_1c + 6);
            }
          }
          FUN_00523120(local_8,param_2,local_9,
                       *(undefined4 *)
                        (*(int *)(param_5 + 0x7894) + param_7 * 300 + 0x10 + local_1c[3] * 0x38),
                       param_8,&local_20,local_1c + 6);
          in_stack_ffffffac = param_8;
        }
      }
    }
  }
  *in_FS_OFFSET = in_stack_ffffffac;
  return;
}

