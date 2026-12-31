namespace ReIV.Tools
{
    /// <summary>Cuerpos originales del banco aislado de CDrawRectDC (reversing/CDrawRectDC).</summary>
    public static class DrawRectBank
    {
        public static readonly DrawListBank.Bank Spec = new DrawListBank.Bank
        {
            Key = "drawrect", Folder = "reversing/CDrawRectDC", SpecFile = "DrawRectBank.cs",
            Classes = new[] { "CBaseDC", "CDrawRectDC" }, Headers = new string[0],
            Scope = "Complete original bodies copied and compared with the C++ reconstruction: object and arena bytes, sequence counter, return values and dependency call arguments. " +
                "Dependencies (delete, draw submit, arena reserve, size vtable slot) are fixtures. No in-game calls, not a native replacement.",
            Bodies = new[]
            {
                new DrawListBank.Body("CDrawRectDC", "Construct", "Construct", 0x7C1110, 115),
                new DrawListBank.Body("CDrawRectDC", "DeletingDestructor", "Destructor", 0x7BF810, 31),
                new DrawListBank.Body("CDrawRectDC", "Draw", "Draw", 0x7BF4A0, 17),
                new DrawListBank.Body("CDrawRectDC", "GetSize", "GetSize", 0xB54E10, 6),
                new DrawListBank.Body("CDrawRectDC", "GetSlot5Value", "Slot5", 0x8C3640, 6),
                new DrawListBank.Body("CDrawRectDC", "ReturnFalse", "ReturnFalse", 0x5FDCD0, 3),
                new DrawListBank.Body("CBaseDC", "Add", "Add", 0x404E90, 80),
                new DrawListBank.Body("CBaseDC", "OperatorNew", "New", 0x7BDD80, 110),
                new DrawListBank.Body("CBaseDC", "ReturnFalse", "ReturnFalse", 0x5FDCD0, 3),
            }
        };
    }
}
