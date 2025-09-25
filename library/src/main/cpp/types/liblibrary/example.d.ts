export interface NativeObjectReference {
    ptr: number;
    owned?: boolean;
}

export interface Callback{
    toTs(): number;
}

export class Shape {
    constructor(r?: NativeObjectReference);
    x: number;
    y: number;
    move(dx: number, dy: number): void;
    area(): number;
    GetPointerAsNumber(): number;
    perimeter(): number;
    Delete();
}

export class CircleC extends Shape {
    constructor(c: Callback | NativeObjectReference);
}

export class Circle extends Shape {
    constructor(r: NativeObjectReference | number);
    radius: number;
    area(): number;
    perimeter(): number;
}
export class Square extends Shape {
    constructor(w: number | NativeObjectReference);
    width: number;
    area(): number;
    perimeter(): number;
}

export class CircleError extends Shape{
    constructor(r: number | NativeObjectReference);
    radius: number;
    area(): number;
    perimeter(): number;
}
